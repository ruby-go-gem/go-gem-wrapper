package ruby

/*
#include "ruby.h"

void jump_over_go_frames(int state);
*/
import "C"

import (
	"reflect"
	"runtime"
	"strings"
)

// Ruby exceptions, `break` and `throw` are non-local jumps implemented by `longjmp`, but cgo doesn't support jumping
// over Go frames. So they are carried across Go frames as follows.
//
//  1. C functions which may jump are called via `rb_protect` (See protected_function.h), and it returns the state of the jump
//  2. [checkJump] converts the state to panic, and Go frames are unwound by the Go runtime
//  3. [recoverJump] converts panic to the state at the entry point from Ruby
//  4. The jump is resumed by `rb_jump_tag` in C after all Go frames have returned

// rubyJump is a value of panic which carries a jump of Ruby
type rubyJump struct {
	state C.int
}

// String is shown when panic is not recovered
func (j *rubyJump) String() string {
	return "ruby: jump of Ruby (exception, break or throw) is being carried across Go"
}

// checkJump resumes the jump when state returned from `rb_protect` isn't zero
func checkJump(state C.int) {
	if state == 0 {
		return
	}

	if canRecoverJump() {
		panic(&rubyJump{state: state})
	}

	// Go was called without [toCMethodPointer] etc. (e.g. Init function and callback of `rb_ivar_foreach`), so there is no
	// recoverJump. Panic must not be used here because it may skip C frames of Ruby. The Go stack leaks in this case.
	C.jump_over_go_frames(state)
}

// recoverJump stores the state of the jump carried by panic. This must be called with `defer` directly.
func recoverJump(state *C.int) {
	r := recover()
	if r == nil {
		return
	}

	jump, ok := r.(*rubyJump)
	if !ok {
		panic(r)
	}

	*state = jump.state
}

var (
	callMethodFuncName = funcName(go_call_method)
	runJobFuncName     = funcName(go_caller_thread_run_job)
)

func funcName(f any) string {
	return runtime.FuncForPC(reflect.ValueOf(f).Pointer()).Name()
}

// canRecoverJump returns whether the innermost entry point from C to Go has recoverJump.
//
// This walks the stack, but it is called only when a jump occurs.
func canRecoverJump() bool {
	pcs := make([]uintptr, 64)
	n := runtime.Callers(2, pcs)
	for n == len(pcs) {
		pcs = make([]uintptr, len(pcs)*2)
		n = runtime.Callers(2, pcs)
	}

	frames := runtime.CallersFrames(pcs[:n])
	enteredFromC := false

	for {
		frame, more := frames.Next()

		switch {
		case isFuncOrClosure(frame.Function, runJobFuncName):
			return !enteredFromC
		case strings.HasPrefix(frame.Function, "runtime.cgocallback"):
			enteredFromC = true
		case enteredFromC && !strings.HasPrefix(frame.Function, "runtime.") && !strings.Contains(frame.Function, "._Cfunc_"):
			// This is the function which called C
			return isFuncOrClosure(frame.Function, callMethodFuncName)
		}

		if !more {
			return false
		}
	}
}

func isFuncOrClosure(name string, target string) bool {
	return name == target || strings.HasPrefix(name, target+".")
}
