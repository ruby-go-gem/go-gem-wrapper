package ruby

/*
#include <stdint.h>

#include "ruby.h"

void run_caller_thread(uintptr_t handle, const VALUE *values, size_t len);
*/
import "C"

import (
	"errors"
	"runtime/cgo"
)

// ErrCallerThreadClosed is returned when the thread which called [WithCallerThread] no longer accepts functions
var ErrCallerThreadClosed = errors.New("ruby: caller thread is closed")

// Results of go_caller_thread_wait. These must be kept in sync with caller_thread.c
const (
	callerThreadInterrupted C.uintptr_t = iota
	callerThreadJob
	callerThreadDone
)

type callerThreadJobRequest struct {
	fn     func() VALUE
	result VALUE
	done   chan struct{}
}

// CallerThread runs functions on the Ruby thread which called [WithCallerThread]
type CallerThread struct {
	jobs chan *callerThreadJobRequest

	// current is accessed only from the Ruby thread
	current *callerThreadJobRequest

	interrupted chan struct{}
	bodyDone    chan struct{}
	closed      chan struct{}
}

// WithCallerThread runs body in a new goroutine and waits for it to return.
//
// CRuby functions can be called only from threads created by Ruby, so calling them directly within goroutine causes SEGV.
// Use [CallerThread.Do] or [CallerThread.Call] to call them on the thread which called WithCallerThread.
//
// WithCallerThread MUST be called from a Ruby thread (e.g. within a Ruby method implemented in Go).
// Ruby's GC can't find objects referenced only from Go. When body or functions run by it use objects created
// before WithCallerThread (e.g. by [String2Value]), pass them as values to protect them until WithCallerThread returns.
// Arguments of a Ruby method don't need to be passed because they are referenced from its caller.
//
// GVL is released while no function is running on the Ruby thread, so other Ruby threads aren't blocked.
//
// When a function raises a Ruby exception or the Ruby thread is interrupted, WithCallerThread doesn't return to Go
// (same as [RbRaise]). In this case body isn't stopped, but its pending and subsequent calls return [ErrCallerThreadClosed].
//
// Leaving Go this way (including `break` and `throw`) is a non-local jump over Go frames, which cgo doesn't support.
// Each jump leaks a part of the Go stack of the Ruby thread, and the process finally crashes with a stack overflow
// after a large number of jumps. This applies also to [RbRaise] and [RbYield] called without WithCallerThread.
// Don't use them for regular control flow in long-running processes. Rescue exceptions within the Ruby block instead.
//
// Example
//
//	//export rb_example_yield_within_goroutine
//	func rb_example_yield_within_goroutine(_ C.VALUE, arg C.VALUE) C.VALUE {
//		var blockResult ruby.VALUE
//
//		ruby.WithCallerThread(func(th *ruby.CallerThread) {
//			var wg sync.WaitGroup
//
//			wg.Go(func() {
//				result, err := th.Call(func() ruby.VALUE {
//					return ruby.RbYield(ruby.VALUE(arg))
//				})
//				if err != nil {
//					return
//				}
//				blockResult = result
//			})
//
//			wg.Wait()
//		})
//
//		return C.VALUE(blockResult)
//	}
func WithCallerThread(body func(th *CallerThread), values ...VALUE) {
	th := &CallerThread{
		jobs:        make(chan *callerThreadJobRequest),
		interrupted: make(chan struct{}, 1),
		bodyDone:    make(chan struct{}),
		closed:      make(chan struct{}),
	}

	go func() {
		defer close(th.bodyDone)
		body(th)
	}()

	// The handle is deleted in go_caller_thread_close
	C.run_caller_thread(C.uintptr_t(cgo.NewHandle(th)), toCArray[VALUE, C.VALUE](values), C.size_t(len(values)))
}

// Call runs fn on the Ruby thread and returns its result. This can be called from any goroutine.
//
// The result is protected from Ruby's GC until [WithCallerThread] returns.
// To build an object from multiple results (e.g. [Slice2rbAry]), do it within another Call before WithCallerThread returns.
// Other objects created in fn aren't protected after fn returns, so return them if they are used by subsequent calls.
//
// Call MUST NOT be called within fn, because it causes a deadlock.
//
// [ErrCallerThreadClosed] is returned when fn couldn't be completed.
func (th *CallerThread) Call(fn func() VALUE) (VALUE, error) {
	job := &callerThreadJobRequest{fn: fn, done: make(chan struct{})}

	select {
	case th.jobs <- job:
	case <-th.closed:
		return 0, ErrCallerThreadClosed
	}

	select {
	case <-job.done:
		return job.result, nil
	case <-th.closed:
	}

	// Both channels may be ready
	select {
	case <-job.done:
		return job.result, nil
	default:
		return 0, ErrCallerThreadClosed
	}
}

// Do runs fn on the Ruby thread and waits for it to return. Use this instead of [CallerThread.Call] when no result is needed.
//
// See [CallerThread.Call] for restrictions.
func (th *CallerThread) Do(fn func()) error {
	_, err := th.Call(func() VALUE {
		fn()
		return VALUE(C.Qnil)
	})

	return err
}

func callerThreadFromHandle(handle C.uintptr_t) *CallerThread {
	return cgo.Handle(handle).Value().(*CallerThread)
}

// go_caller_thread_wait waits for the next event. This is called without GVL.
//
//export go_caller_thread_wait
func go_caller_thread_wait(handle C.uintptr_t) C.uintptr_t {
	th := callerThreadFromHandle(handle)

	select {
	case th.current = <-th.jobs:
		return callerThreadJob
	case <-th.bodyDone:
		return callerThreadDone
	case <-th.interrupted:
		return callerThreadInterrupted
	}
}

// go_caller_thread_interrupt wakes up go_caller_thread_wait. This is called from other threads.
//
//export go_caller_thread_interrupt
func go_caller_thread_interrupt(handle C.uintptr_t) {
	select {
	case callerThreadFromHandle(handle).interrupted <- struct{}{}:
	default:
		// Already notified
	}
}

// go_caller_thread_run_job runs the function received by go_caller_thread_wait. This is called with GVL.
//
//export go_caller_thread_run_job
func go_caller_thread_run_job(handle C.uintptr_t) C.VALUE {
	th := callerThreadFromHandle(handle)

	job := th.current
	th.current = nil

	job.result = job.fn()
	close(job.done)

	return C.VALUE(job.result)
}

// go_caller_thread_close releases goroutines waiting for the Ruby thread.
//
//export go_caller_thread_close
func go_caller_thread_close(handle C.uintptr_t) {
	th := callerThreadFromHandle(handle)

	cgo.Handle(handle).Delete()
	close(th.closed)
}
