package main

/*
#include "example.h"

VALUE rb_example_jump_yield_with_defer(VALUE self);
VALUE rb_example_jump_deferred_count(VALUE self);
VALUE rb_example_jump_raise(VALUE self, VALUE message);
VALUE rb_example_jump_raise_directly(VALUE self);
VALUE rb_example_jump_raise_in_c(VALUE self);
VALUE rb_example_jump_protect(VALUE self, VALUE message);
VALUE rb_example_jump_rescue(VALUE self, VALUE message);
VALUE rb_example_jump_go_stack_size(VALUE self);
VALUE rb_example_jump_args(int argc, VALUE *argv, VALUE self);
VALUE rb_example_jump_args_array(VALUE self, VALUE args);
VALUE rb_example_jump_args3(VALUE self, VALUE a, VALUE b, VALUE c);

VALUE rb_example_jump_raise_callback(VALUE message);
VALUE rb_example_jump_rescue_callback(VALUE arg, VALUE exception);
VALUE rb_example_jump_each(VALUE self, VALUE ary, VALUE stop);
VALUE rb_example_jump_each_callback(VALUE yielded_arg, VALUE callback_arg, int argc, VALUE *argv, VALUE blockarg);
VALUE rb_example_jump_hash_foreach(VALUE self, VALUE hash);
int rb_example_jump_hash_foreach_callback(VALUE key, VALUE value, VALUE arg);
*/
import "C"

import (
	"runtime"
	"unsafe"

	"github.com/ruby-go-gem/go-gem-wrapper/ruby"
)

var deferredCount int

//export rb_example_jump_yield_with_defer
func rb_example_jump_yield_with_defer(_ C.VALUE) C.VALUE {
	defer func() { deferredCount++ }()

	return C.VALUE(ruby.RbYield(ruby.Qnil()))
}

//export rb_example_jump_deferred_count
func rb_example_jump_deferred_count(_ C.VALUE) C.VALUE {
	return C.VALUE(ruby.INT2NUM(deferredCount))
}

//export rb_example_jump_raise
func rb_example_jump_raise(_ C.VALUE, message C.VALUE) C.VALUE {
	ruby.RbRaise(ruby.VALUE(C.rb_eArgError), "%s", ruby.Value2String(ruby.VALUE(message)))
	return C.Qnil
}

// rb_example_jump_raise_directly raises an exception without the wrapper
//
//export rb_example_jump_raise_directly
func rb_example_jump_raise_directly(_ C.VALUE) C.VALUE {
	exception := ruby.RbExcNewStr(ruby.VALUE(C.rb_eArgError), ruby.String2Value("direct"))
	C.rb_exc_raise(C.VALUE(exception))
	return C.Qnil
}

// rb_example_jump_raise_callback is called directly from CRuby, not as a method
//
//export rb_example_jump_raise_callback
func rb_example_jump_raise_callback(message C.VALUE) C.VALUE {
	return rb_example_jump_raise(C.Qnil, message)
}

//export rb_example_jump_rescue_callback
func rb_example_jump_rescue_callback(_ C.VALUE, exception C.VALUE) C.VALUE {
	return exception
}

// rb_example_jump_protect returns the state, and leaves the exception in $!
//
//export rb_example_jump_protect
func rb_example_jump_protect(_ C.VALUE, message C.VALUE) C.VALUE {
	var state int
	ruby.RbProtect(unsafe.Pointer(C.rb_example_jump_raise_callback), ruby.VALUE(message), &state)

	// Resume the exception stopped by RbProtect
	ruby.RbJumpTag(state)

	return C.Qnil
}

//export rb_example_jump_rescue
func rb_example_jump_rescue(_ C.VALUE, message C.VALUE) C.VALUE {
	return C.VALUE(ruby.RbRescue(
		unsafe.Pointer(C.rb_example_jump_raise_callback), ruby.VALUE(message),
		unsafe.Pointer(C.rb_example_jump_rescue_callback), ruby.Qnil(),
	))
}

// rb_example_jump_each_callback yields each element. It breaks at the element equal to callbackArg
//
//export rb_example_jump_each_callback
func rb_example_jump_each_callback(yieldedArg C.VALUE, callbackArg C.VALUE, argc C.int, argv *C.VALUE, blockarg C.VALUE) C.VALUE {
	if yieldedArg == callbackArg {
		ruby.RbIterBreakValue(ruby.VALUE(yieldedArg))
	}

	return C.VALUE(ruby.RbYield(ruby.VALUE(yieldedArg)))
}

//export rb_example_jump_each
func rb_example_jump_each(_ C.VALUE, ary C.VALUE, stop C.VALUE) C.VALUE {
	var argv ruby.VALUE
	callback := ruby.RbBlockCallFuncT(C.rb_example_jump_each_callback)

	return C.VALUE(ruby.RbBlockCall(ruby.VALUE(ary), ruby.RbIntern("each"), 0, &argv, callback, ruby.VALUE(stop)))
}

//export rb_example_jump_hash_foreach_callback
func rb_example_jump_hash_foreach_callback(key C.VALUE, value C.VALUE, arg C.VALUE) C.int {
	ruby.RbYield(ruby.VALUE(value))
	return 0
}

//export rb_example_jump_hash_foreach
func rb_example_jump_hash_foreach(_ C.VALUE, hash C.VALUE) C.VALUE {
	ruby.RbHashForeach(ruby.VALUE(hash), unsafe.Pointer(C.rb_example_jump_hash_foreach_callback), ruby.Qnil())
	return hash
}

//export rb_example_jump_go_stack_size
func rb_example_jump_go_stack_size(_ C.VALUE) C.VALUE {
	var stats runtime.MemStats
	runtime.ReadMemStats(&stats)

	return C.VALUE(ruby.INT2NUM(int(stats.StackInuse)))
}

//export rb_example_jump_args
func rb_example_jump_args(argc C.int, argv *C.VALUE, _ C.VALUE) C.VALUE {
	args := unsafe.Slice((*ruby.VALUE)(unsafe.Pointer(argv)), int(argc))
	return C.VALUE(ruby.Slice2rbAry(args))
}

//export rb_example_jump_args_array
func rb_example_jump_args_array(_ C.VALUE, args C.VALUE) C.VALUE {
	return args
}

//export rb_example_jump_args3
func rb_example_jump_args3(_ C.VALUE, a C.VALUE, b C.VALUE, c C.VALUE) C.VALUE {
	return C.VALUE(ruby.Slice2rbAry([]ruby.VALUE{ruby.VALUE(a), ruby.VALUE(b), ruby.VALUE(c)}))
}

// defineSetMethodsToExampleJump is overwritten in jump_set.go when the Ruby version supports it
var defineSetMethodsToExampleJump = func(_ ruby.VALUE) {}

// defineMethodsToExampleJump define methods in Example::Jump
func defineMethodsToExampleJump(rb_mExample ruby.VALUE) {
	rb_mJump := ruby.RbDefineModuleUnder(rb_mExample, "Jump")

	ruby.RbDefineSingletonMethod(rb_mJump, "yield_with_defer", C.rb_example_jump_yield_with_defer, 0)
	ruby.RbDefineSingletonMethod(rb_mJump, "deferred_count", C.rb_example_jump_deferred_count, 0)
	ruby.RbDefineSingletonMethod(rb_mJump, "raise_error", C.rb_example_jump_raise, 1)
	ruby.RbDefineSingletonMethod(rb_mJump, "raise_directly", C.rb_example_jump_raise_directly, 0)
	ruby.RbDefineSingletonMethod(rb_mJump, "raise_in_c", ruby.CFunction(C.rb_example_jump_raise_in_c), 0)
	ruby.RbDefineSingletonMethod(rb_mJump, "protect", C.rb_example_jump_protect, 1)
	ruby.RbDefineSingletonMethod(rb_mJump, "rescue_error", C.rb_example_jump_rescue, 1)
	ruby.RbDefineSingletonMethod(rb_mJump, "call_each", C.rb_example_jump_each, 2)
	ruby.RbDefineSingletonMethod(rb_mJump, "hash_foreach", C.rb_example_jump_hash_foreach, 1)
	ruby.RbDefineSingletonMethod(rb_mJump, "go_stack_size", C.rb_example_jump_go_stack_size, 0)
	ruby.RbDefineSingletonMethod(rb_mJump, "args", C.rb_example_jump_args, -1)
	ruby.RbDefineSingletonMethod(rb_mJump, "args_array", C.rb_example_jump_args_array, -2)
	ruby.RbDefineSingletonMethod(rb_mJump, "args3", C.rb_example_jump_args3, 3)

	defineSetMethodsToExampleJump(rb_mJump)
}
