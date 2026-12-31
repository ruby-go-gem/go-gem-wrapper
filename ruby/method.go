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
