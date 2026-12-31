#include <stdint.h>

#include "protected_function.h"
#include "ruby/thread.h"

// Results of go_caller_thread_wait. These must be kept in sync with caller_thread.go
//
// 0 is reserved because rb_thread_call_without_gvl may return it without calling the function
#define CALLER_THREAD_JOB 1
#define CALLER_THREAD_DONE 2

// Defined in caller_thread.go
uintptr_t go_caller_thread_wait(uintptr_t);
void go_caller_thread_interrupt(uintptr_t);
int go_caller_thread_run_job(uintptr_t, VALUE *);
void go_caller_thread_close(uintptr_t);

static void *
caller_thread_wait(void *handle)
{
    return (void *)go_caller_thread_wait((uintptr_t)handle);
}

static void
caller_thread_interrupt(void *handle)
{
    go_caller_thread_interrupt((uintptr_t)handle);
}

static VALUE
caller_thread_loop(VALUE handle)
{
    // Ruby's GC can't find objects which are referenced only from Go, so they are kept here
    VALUE results = rb_ary_new();

    for (;;) {
        // NOTE: This may raise when the thread is interrupted (e.g. Thread#kill, Timeout and SIGINT)
        uintptr_t state = (uintptr_t)rb_thread_call_without_gvl(
            caller_thread_wait, (void *)handle, caller_thread_interrupt, (void *)handle);

        if (state == CALLER_THREAD_DONE) {
            break;
        }

        if (state == CALLER_THREAD_JOB) {
            VALUE result = Qnil;
            unreturned_go_calls++;
            int job_state = go_caller_thread_run_job((uintptr_t)handle, &result);
            unreturned_go_calls--;

            // No Go frame of the job remains here
            if (job_state) {
                rb_jump_tag(job_state);
            }

            if (!RB_SPECIAL_CONST_P(result)) {
                rb_ary_push(results, result);
            }
        }
    }

    RB_GC_GUARD(results);

    return Qnil;
}

static VALUE
caller_thread_close(VALUE handle)
{
    go_caller_thread_close((uintptr_t)handle);
    return Qnil;
}

static VALUE
caller_thread_run(VALUE handle)
{
    // Goroutines waiting for the Ruby thread must be released even if the loop is left by a jump
    return rb_ensure(caller_thread_loop, handle, caller_thread_close, handle);
}

// Returns the state of a jump occurred in the loop
int
run_caller_thread(uintptr_t handle, const VALUE *values, size_t len)
{
    // Ruby's GC scans the machine stack but not Go's memory, so values are copied to the stack before any allocation
    volatile VALUE *guarded = ALLOCA_N(VALUE, len + 1);
    for (size_t i = 0; i < len; i++) {
        guarded[i] = values[i];
    }

    int state = protected_call(caller_thread_run, (VALUE)handle);

    // Keep the copied values alive until here
    for (size_t i = 0; i < len; i++) {
        (void)guarded[i];
    }

    return state;
}
