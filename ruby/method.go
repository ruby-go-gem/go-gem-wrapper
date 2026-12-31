package ruby

/*
#include "ruby.h"

void *register_go_method(void *func, int arity);
void invoke_go_method(void *call);
*/
import "C"

import (
	"sync"
	"unsafe"
)

// arityBlock is pseudo arity for `rb_block_call_func_t`. This must be kept in sync with method.c
const arityBlock = 16

var registerMethodMutex sync.Mutex

// cFunctions has pointers passed to [CFunction]. This is guarded by registerMethodMutex
var cFunctions = map[unsafe.Pointer]struct{}{}

// CFunction marks ptr as a function written in C, and returns ptr as is.
//
// Functions passed to [RbDefineMethod], [RbProtect] etc. are called via Go to unwind Go frames when Ruby jumps
// (e.g. exception). But a function written in C jumps by itself and skips the Go frames, so the Go stack leaks.
// Functions marked by CFunction are called directly from Ruby.
//
// Don't use this for functions implemented in Go.
//
// Example
//
//	ruby.RbDefineMethod(rb_cFoo, "bar", ruby.CFunction(C.rb_foo_bar), 0)
func CFunction(ptr unsafe.Pointer) unsafe.Pointer {
	registerMethodMutex.Lock()
	defer registerMethodMutex.Unlock()

	cFunctions[ptr] = struct{}{}

	return ptr
}

// toCMethodPointer converts a pointer of Go method to a C function pointer which can be passed to `rb_define_method` etc.
//
// The returned function calls the method and resumes jumps of Ruby after all Go frames have returned.
func toCMethodPointer(ptr unsafe.Pointer, arity int) *[0]byte {
	if arity == arityBlock {
		// This isn't a valid arity for methods. Let Ruby raise an error
		return toCFunctionPointer(ptr)
	}

	return registerGoFunction(ptr, arity)
}

// toCCallbackPointer is same as [toCMethodPointer], but this is for callbacks which receive argc+1 of [VALUE].
// (e.g. `func` of `rb_protect`)
func toCCallbackPointer(ptr unsafe.Pointer, argc int) *[0]byte {
	return registerGoFunction(ptr, argc)
}

// toCBlockPointer is same as [toCMethodPointer], but this is for `rb_block_call_func_t`
func toCBlockPointer(fun RbBlockCallFuncT) C.rb_block_call_func_t {
	return C.rb_block_call_func_t(unsafe.Pointer(registerGoFunction(unsafe.Pointer(fun), arityBlock)))
}

func registerGoFunction(ptr unsafe.Pointer, arity int) *[0]byte {
	registerMethodMutex.Lock()
	defer registerMethodMutex.Unlock()

	if _, ok := cFunctions[ptr]; ok {
		return toCFunctionPointer(ptr)
	}

	return toCFunctionPointer(C.register_go_method(ptr, C.int(arity)))
}

// go_call_method calls a method implemented in Go and returns the state of a jump occurred in it.
//
//export go_call_method
func go_call_method(call unsafe.Pointer) (state C.int) {
	defer recoverJump(&state)

	C.invoke_go_method(call)

	return 0
}
