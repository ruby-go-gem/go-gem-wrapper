#include "example.h"

// This is a method written in C, not Go
VALUE
rb_example_jump_raise_in_c(VALUE self)
{
    rb_raise(rb_eArgError, "in C");
}
