#include "ruby.h"

// Ruby calls a C function without telling which method it is, so each Go function passed to Ruby needs its own C function (trampoline).
// They are defined statically because C can't create functions at runtime.
//
// When trampolines are exhausted, Go functions are called directly. They work, but jumps of Ruby leak the Go stack.
#define SLOTS_LARGE 512
#define SLOTS_SMALL 64

// Pseudo arities for callbacks whose types differ from methods. These must be kept in sync with method.go
#define ARITY_BLOCK 16        // rb_block_call_func_t
#define ARITY_SET_FOREACH 17  // int (*)(VALUE element, VALUE arg)
#define ARITY_HASH_FOREACH 18 // int (*)(VALUE key, VALUE value, VALUE arg)
#define ARITY_MAX ARITY_HASH_FOREACH

struct go_method_call {
    void *func;
    int arity;
    int argc;
    const VALUE *argv;
    VALUE self;

    // These are used only when arity is ARITY_BLOCK
    VALUE callback_arg;
    VALUE blockarg;

    VALUE result;
};

// Number of calls from Ruby to Go which haven't returned in this thread.
// When Go frames are skipped by a jump, this remains incremented. (See protected_call in protected_function.h)
__thread unsigned long unreturned_go_calls = 0;

void
jump_over_go_frames(int state)
{
    unreturned_go_calls++;
    rb_jump_tag(state);
}

// Defined in method.go
int go_call_method(void *);

// Called from go_call_method. Don't call functions which may jump here.
void
invoke_go_method(void *ptr)
{
    struct go_method_call *call = ptr;
    const VALUE *v = call->argv;
    VALUE self = call->self;

    switch (call->arity) {
      case -2:
        call->result = ((VALUE(*)(VALUE, VALUE))call->func)(self, v[0]);
        break;
      case -1:
        call->result = ((VALUE(*)(int, const VALUE *, VALUE))call->func)(call->argc, v, self);
        break;
      case 0:
        call->result = ((VALUE(*)(VALUE))call->func)(self);
        break;
      case 1:
        call->result = ((VALUE(*)(VALUE, VALUE))call->func)(self, v[0]);
        break;
      case 2:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE))call->func)(self, v[0], v[1]);
        break;
      case 3:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2]);
        break;
      case 4:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3]);
        break;
      case 5:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4]);
        break;
      case 6:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4], v[5]);
        break;
      case 7:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
        break;
      case 8:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]);
        break;
      case 9:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8]);
        break;
      case 10:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9]);
        break;
      case 11:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10]);
        break;
      case 12:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10], v[11]);
        break;
      case 13:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10], v[11], v[12]);
        break;
      case 14:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10], v[11], v[12], v[13]);
        break;
      case 15:
        call->result = ((VALUE(*)(VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE))call->func)(self, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10], v[11], v[12], v[13], v[14]);
        break;
      case ARITY_BLOCK:
        call->result = ((rb_block_call_func_t)call->func)(self, call->callback_arg, call->argc, v, call->blockarg);
        break;
      case ARITY_SET_FOREACH:
        call->result = (VALUE)((int(*)(VALUE, VALUE))call->func)(self, v[0]);
        break;
      case ARITY_HASH_FOREACH:
        call->result = (VALUE)((int(*)(VALUE, VALUE, VALUE))call->func)(self, v[0], v[1]);
        break;
    }
}

static VALUE
run_method(struct go_method_call *call)
{
    unreturned_go_calls++;
    int state = go_call_method(call);
    unreturned_go_calls--;

    // No Go frame of this call remains here
    if (state) {
        rb_jump_tag(state);
    }

    return call->result;
}

static VALUE
call_method(void *func, int arity, int argc, const VALUE *argv, VALUE self)
{
    struct go_method_call call = {func, arity, argc, argv, self, Qnil, Qnil, Qnil};
    return run_method(&call);
}

static VALUE
call_block(void *func, VALUE yielded_arg, VALUE callback_arg, int argc, const VALUE *argv, VALUE blockarg)
{
    struct go_method_call call = {func, ARITY_BLOCK, argc, argv, yielded_arg, callback_arg, blockarg, Qnil};
    return run_method(&call);
}

// Repeat m(prefix, n) with n = 0 ... 63 (or 511). n is an octal number
#define REPEAT_8(m, p, n) m(p, n##0) m(p, n##1) m(p, n##2) m(p, n##3) m(p, n##4) m(p, n##5) m(p, n##6) m(p, n##7)
#define REPEAT_64(m, p, n) \
    REPEAT_8(m, p, n##0) REPEAT_8(m, p, n##1) REPEAT_8(m, p, n##2) REPEAT_8(m, p, n##3) \
    REPEAT_8(m, p, n##4) REPEAT_8(m, p, n##5) REPEAT_8(m, p, n##6) REPEAT_8(m, p, n##7)
#define REPEAT_SMALL(m, p) REPEAT_64(m, p, 0)
#define REPEAT_LARGE(m, p) \
    REPEAT_64(m, p, 00) REPEAT_64(m, p, 01) REPEAT_64(m, p, 02) REPEAT_64(m, p, 03) \
    REPEAT_64(m, p, 04) REPEAT_64(m, p, 05) REPEAT_64(m, p, 06) REPEAT_64(m, p, 07)

#define TRAMPOLINE_NAME(p, n) trampoline_##p##_##n,

static void *funcs_m1[SLOTS_LARGE];
#define TRAMPOLINE_m1(p, n) \
    static VALUE trampoline_m1_##n(int argc, const VALUE *argv, VALUE self) \
    { \
        return call_method(funcs_m1[n], -1, argc, argv, self); \
    }
REPEAT_LARGE(TRAMPOLINE_m1, m1)
static void *const trampolines_m1[] = {REPEAT_LARGE(TRAMPOLINE_NAME, m1)};

static void *funcs_0[SLOTS_LARGE];
#define TRAMPOLINE_0(p, n) \
    static VALUE trampoline_0_##n(VALUE self) \
    { \
        return call_method(funcs_0[n], 0, 0, NULL, self); \
    }
REPEAT_LARGE(TRAMPOLINE_0, 0)
static void *const trampolines_0[] = {REPEAT_LARGE(TRAMPOLINE_NAME, 0)};

static void *funcs_1[SLOTS_LARGE];
#define TRAMPOLINE_1(p, n) \
    static VALUE trampoline_1_##n(VALUE self, VALUE a1) \
    { \
        const VALUE argv[] = {a1}; \
        return call_method(funcs_1[n], 1, 1, argv, self); \
    }
REPEAT_LARGE(TRAMPOLINE_1, 1)
static void *const trampolines_1[] = {REPEAT_LARGE(TRAMPOLINE_NAME, 1)};

static void *funcs_2[SLOTS_LARGE];
#define TRAMPOLINE_2(p, n) \
    static VALUE trampoline_2_##n(VALUE self, VALUE a1, VALUE a2) \
    { \
        const VALUE argv[] = {a1, a2}; \
        return call_method(funcs_2[n], 2, 2, argv, self); \
    }
REPEAT_LARGE(TRAMPOLINE_2, 2)
static void *const trampolines_2[] = {REPEAT_LARGE(TRAMPOLINE_NAME, 2)};

static void *funcs_3[SLOTS_LARGE];
#define TRAMPOLINE_3(p, n) \
    static VALUE trampoline_3_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3) \
    { \
        const VALUE argv[] = {a1, a2, a3}; \
        return call_method(funcs_3[n], 3, 3, argv, self); \
    }
REPEAT_LARGE(TRAMPOLINE_3, 3)
static void *const trampolines_3[] = {REPEAT_LARGE(TRAMPOLINE_NAME, 3)};

static void *funcs_m2[SLOTS_SMALL];
#define TRAMPOLINE_m2(p, n) \
    static VALUE trampoline_m2_##n(VALUE self, VALUE args) \
    { \
        return call_method(funcs_m2[n], -2, 1, &args, self); \
    }
REPEAT_SMALL(TRAMPOLINE_m2, m2)
static void *const trampolines_m2[] = {REPEAT_SMALL(TRAMPOLINE_NAME, m2)};

static void *funcs_4[SLOTS_SMALL];
#define TRAMPOLINE_4(p, n) \
    static VALUE trampoline_4_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4}; \
        return call_method(funcs_4[n], 4, 4, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_4, 4)
static void *const trampolines_4[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 4)};

static void *funcs_5[SLOTS_SMALL];
#define TRAMPOLINE_5(p, n) \
    static VALUE trampoline_5_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5}; \
        return call_method(funcs_5[n], 5, 5, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_5, 5)
static void *const trampolines_5[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 5)};

static void *funcs_6[SLOTS_SMALL];
#define TRAMPOLINE_6(p, n) \
    static VALUE trampoline_6_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5, VALUE a6) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5, a6}; \
        return call_method(funcs_6[n], 6, 6, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_6, 6)
static void *const trampolines_6[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 6)};

static void *funcs_7[SLOTS_SMALL];
#define TRAMPOLINE_7(p, n) \
    static VALUE trampoline_7_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5, VALUE a6, VALUE a7) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5, a6, a7}; \
        return call_method(funcs_7[n], 7, 7, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_7, 7)
static void *const trampolines_7[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 7)};

static void *funcs_8[SLOTS_SMALL];
#define TRAMPOLINE_8(p, n) \
    static VALUE trampoline_8_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5, VALUE a6, VALUE a7, VALUE a8) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5, a6, a7, a8}; \
        return call_method(funcs_8[n], 8, 8, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_8, 8)
static void *const trampolines_8[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 8)};

static void *funcs_9[SLOTS_SMALL];
#define TRAMPOLINE_9(p, n) \
    static VALUE trampoline_9_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5, VALUE a6, VALUE a7, VALUE a8, VALUE a9) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5, a6, a7, a8, a9}; \
        return call_method(funcs_9[n], 9, 9, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_9, 9)
static void *const trampolines_9[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 9)};

static void *funcs_10[SLOTS_SMALL];
#define TRAMPOLINE_10(p, n) \
    static VALUE trampoline_10_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5, VALUE a6, VALUE a7, VALUE a8, VALUE a9, VALUE a10) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}; \
        return call_method(funcs_10[n], 10, 10, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_10, 10)
static void *const trampolines_10[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 10)};

static void *funcs_11[SLOTS_SMALL];
#define TRAMPOLINE_11(p, n) \
    static VALUE trampoline_11_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5, VALUE a6, VALUE a7, VALUE a8, VALUE a9, VALUE a10, VALUE a11) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}; \
        return call_method(funcs_11[n], 11, 11, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_11, 11)
static void *const trampolines_11[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 11)};

static void *funcs_12[SLOTS_SMALL];
#define TRAMPOLINE_12(p, n) \
    static VALUE trampoline_12_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5, VALUE a6, VALUE a7, VALUE a8, VALUE a9, VALUE a10, VALUE a11, VALUE a12) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}; \
        return call_method(funcs_12[n], 12, 12, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_12, 12)
static void *const trampolines_12[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 12)};

static void *funcs_13[SLOTS_SMALL];
#define TRAMPOLINE_13(p, n) \
    static VALUE trampoline_13_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5, VALUE a6, VALUE a7, VALUE a8, VALUE a9, VALUE a10, VALUE a11, VALUE a12, VALUE a13) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13}; \
        return call_method(funcs_13[n], 13, 13, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_13, 13)
static void *const trampolines_13[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 13)};

static void *funcs_14[SLOTS_SMALL];
#define TRAMPOLINE_14(p, n) \
    static VALUE trampoline_14_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5, VALUE a6, VALUE a7, VALUE a8, VALUE a9, VALUE a10, VALUE a11, VALUE a12, VALUE a13, VALUE a14) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}; \
        return call_method(funcs_14[n], 14, 14, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_14, 14)
static void *const trampolines_14[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 14)};

static void *funcs_15[SLOTS_SMALL];
#define TRAMPOLINE_15(p, n) \
    static VALUE trampoline_15_##n(VALUE self, VALUE a1, VALUE a2, VALUE a3, VALUE a4, VALUE a5, VALUE a6, VALUE a7, VALUE a8, VALUE a9, VALUE a10, VALUE a11, VALUE a12, VALUE a13, VALUE a14, VALUE a15) \
    { \
        const VALUE argv[] = {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}; \
        return call_method(funcs_15[n], 15, 15, argv, self); \
    }
REPEAT_SMALL(TRAMPOLINE_15, 15)
static void *const trampolines_15[] = {REPEAT_SMALL(TRAMPOLINE_NAME, 15)};

static void *funcs_block[SLOTS_SMALL];
#define TRAMPOLINE_block(p, n) \
    static VALUE trampoline_block_##n(VALUE yielded_arg, VALUE callback_arg, int argc, const VALUE *argv, VALUE blockarg) \
    { \
        return call_block(funcs_block[n], yielded_arg, callback_arg, argc, argv, blockarg); \
    }
REPEAT_SMALL(TRAMPOLINE_block, block)
static void *const trampolines_block[] = {REPEAT_SMALL(TRAMPOLINE_NAME, block)};

static void *funcs_set_foreach[SLOTS_SMALL];
#define TRAMPOLINE_set_foreach(p, n) \
    static int trampoline_set_foreach_##n(VALUE element, VALUE arg) \
    { \
        return (int)call_method(funcs_set_foreach[n], ARITY_SET_FOREACH, 1, &arg, element); \
    }
REPEAT_SMALL(TRAMPOLINE_set_foreach, set_foreach)
static void *const trampolines_set_foreach[] = {REPEAT_SMALL(TRAMPOLINE_NAME, set_foreach)};

static void *funcs_hash_foreach[SLOTS_SMALL];
#define TRAMPOLINE_hash_foreach(p, n) \
    static int trampoline_hash_foreach_##n(VALUE key, VALUE value, VALUE arg) \
    { \
        const VALUE argv[] = {value, arg}; \
        return (int)call_method(funcs_hash_foreach[n], ARITY_HASH_FOREACH, 2, argv, key); \
    }
REPEAT_SMALL(TRAMPOLINE_hash_foreach, hash_foreach)
static void *const trampolines_hash_foreach[] = {REPEAT_SMALL(TRAMPOLINE_NAME, hash_foreach)};

#define TRAMPOLINE_TABLE(k) {funcs_##k, trampolines_##k, sizeof(funcs_##k) / sizeof(funcs_##k[0])}

// The index is arity + 2
static const struct {
    void **funcs;
    void *const *trampolines;
    size_t size;
} tables[] = {
    TRAMPOLINE_TABLE(m2),
    TRAMPOLINE_TABLE(m1),
    TRAMPOLINE_TABLE(0),
    TRAMPOLINE_TABLE(1),
    TRAMPOLINE_TABLE(2),
    TRAMPOLINE_TABLE(3),
    TRAMPOLINE_TABLE(4),
    TRAMPOLINE_TABLE(5),
    TRAMPOLINE_TABLE(6),
    TRAMPOLINE_TABLE(7),
    TRAMPOLINE_TABLE(8),
    TRAMPOLINE_TABLE(9),
    TRAMPOLINE_TABLE(10),
    TRAMPOLINE_TABLE(11),
    TRAMPOLINE_TABLE(12),
    TRAMPOLINE_TABLE(13),
    TRAMPOLINE_TABLE(14),
    TRAMPOLINE_TABLE(15),
    TRAMPOLINE_TABLE(block),
    TRAMPOLINE_TABLE(set_foreach),
    TRAMPOLINE_TABLE(hash_foreach),
};

// Returns the trampoline for the Go function. The caller must not call this concurrently.
void *
register_go_method(void *func, int arity)
{
    if (func == NULL || arity < -2 || arity > ARITY_MAX) {
        // Let Ruby handle it
        return func;
    }

    for (size_t i = 0; i < tables[arity + 2].size; i++) {
        void **slot = &tables[arity + 2].funcs[i];

        if (*slot == NULL) {
            *slot = func;
        }

        if (*slot == func) {
            return tables[arity + 2].trampolines[i];
        }
    }

    return func;
}
