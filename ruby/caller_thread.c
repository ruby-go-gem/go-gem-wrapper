#include <stdint.h>

#include "ruby.h"
#include "ruby/thread.h"

// Results of go_caller_thread_wait. These must be kept in sync with caller_thread.go
//
// 0 is reserved because rb_thread_call_without_gvl may return it without calling the function
#define CALLER_THREAD_JOB 1
#define CALLER_THREAD_DONE 2

// Defined in caller_thread.go
uintptr_t go_caller_thread_wait(uintptr_t);
void go_caller_thread_interrupt(uintptr_t);
VALUE go_caller_thread_run_job(uintptr_t);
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
            VALUE result = go_caller_thread_run_job((uintptr_t)handle);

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

void
run_caller_thread(uintptr_t handle, const VALUE *values, size_t len)
{
    // Ruby's GC scans the machine stack but not Go's memory, so values are copied to the stack before any allocation
    volatile VALUE *guarded = ALLOCA_N(VALUE, len + 1);
    for (size_t i = 0; i < len; i++) {
        guarded[i] = values[i];
    }

    // Exceptions, `break` and `throw` skip Go's `defer`, so rb_ensure is needed to release goroutines
    rb_ensure(caller_thread_loop, (VALUE)handle, caller_thread_close, (VALUE)handle);

    // Keep the copied values alive until here
    for (size_t i = 0; i < len; i++) {
        (void)guarded[i];
    }
}
