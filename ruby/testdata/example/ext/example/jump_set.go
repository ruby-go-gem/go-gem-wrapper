//go:build !ruby_3_3 && !ruby_3_4

package main

/*
#include "example.h"

VALUE rb_example_jump_set_foreach(VALUE self, VALUE set);
int rb_example_jump_set_foreach_callback(VALUE element, VALUE arg);
*/
import "C"

import (
	"unsafe"

	"github.com/ruby-go-gem/go-gem-wrapper/ruby"
)

//export rb_example_jump_set_foreach_callback
func rb_example_jump_set_foreach_callback(element C.VALUE, arg C.VALUE) C.int {
	ruby.RbYield(ruby.VALUE(element))
	return 0
}

//export rb_example_jump_set_foreach
func rb_example_jump_set_foreach(_ C.VALUE, set C.VALUE) C.VALUE {
	ruby.RbSetForeach(ruby.VALUE(set), unsafe.Pointer(C.rb_example_jump_set_foreach_callback), ruby.Qnil())
	return set
}

func init() {
	// rb_set_foreach is available since Ruby 4.0
	defineSetMethodsToExampleJump = func(rb_mJump ruby.VALUE) {
		ruby.RbDefineSingletonMethod(rb_mJump, "set_foreach", C.rb_example_jump_set_foreach, 1)
	}
}
