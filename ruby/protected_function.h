#ifndef GO_GEM_PROTECTED_FUNCTION_H
#define GO_GEM_PROTECTED_FUNCTION_H 1

#include "ruby.h"
#include "ruby/version.h"

// Wrappers to call C functions which may jump (raise an exception etc.) via rb_protect. See jump.go for details.
//
// PROTECT_n(return type, name, type of argument 1, ..., type of argument n) defines the following function.
//
//     struct { return type ret; int state; } protected_name(argument 1, ..., argument n)
//
// _tools/ruby_h_to_go reads this file, and generated Go functions listed here call protected_name instead of name.
// When you change this file, run `bundle exec rake ruby_h_to_go` with all supported Ruby versions.

// Defined in method.c
extern __thread unsigned long unreturned_go_calls;

static inline int
protected_call(VALUE (*func)(VALUE), VALUE arg)
{
    int state = 0;
    unsigned long go_calls = unreturned_go_calls;

    rb_protect(func, arg, &state);

    // The Go runtime crashes if C returns to Go after Go frames were skipped, so continue the jump without returning.
    // This occurs when a C function which isn't listed here jumps, and the Go stack leaks in this case.
    if (state && unreturned_go_calls != go_calls) {
        rb_jump_tag(state);
    }

    return state;
}

#define PROTECT_0(type, name) \
    typedef struct { type ret; int state; } protected_##name##_result; \
    struct protected_##name##_args { type ret; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        p->ret = name(); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(void) \
    { \
        struct protected_##name##_args args = {0}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        result.ret = args.ret; \
        return result; \
    }

#define PROTECT_VOID_0(name) \
    typedef struct { int state; } protected_##name##_result; \
    struct protected_##name##_args { char dummy; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        name(); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(void) \
    { \
        struct protected_##name##_args args = {0}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        return result; \
    }

#define PROTECT_1(type, name, t1) \
    typedef struct { type ret; int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; type ret; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        p->ret = name(p->a1); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1) \
    { \
        struct protected_##name##_args args = {.a1 = a1}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        result.ret = args.ret; \
        return result; \
    }

#define PROTECT_VOID_1(name, t1) \
    typedef struct { int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; char dummy; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        name(p->a1); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1) \
    { \
        struct protected_##name##_args args = {.a1 = a1}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        return result; \
    }

#define PROTECT_2(type, name, t1, t2) \
    typedef struct { type ret; int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; type ret; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        p->ret = name(p->a1, p->a2); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        result.ret = args.ret; \
        return result; \
    }

#define PROTECT_VOID_2(name, t1, t2) \
    typedef struct { int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; char dummy; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        name(p->a1, p->a2); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        return result; \
    }

#define PROTECT_3(type, name, t1, t2, t3) \
    typedef struct { type ret; int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; t3 a3; type ret; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        p->ret = name(p->a1, p->a2, p->a3); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2, t3 a3) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2, .a3 = a3}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        result.ret = args.ret; \
        return result; \
    }

#define PROTECT_VOID_3(name, t1, t2, t3) \
    typedef struct { int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; t3 a3; char dummy; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        name(p->a1, p->a2, p->a3); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2, t3 a3) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2, .a3 = a3}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        return result; \
    }

#define PROTECT_4(type, name, t1, t2, t3, t4) \
    typedef struct { type ret; int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; t3 a3; t4 a4; type ret; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        p->ret = name(p->a1, p->a2, p->a3, p->a4); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2, t3 a3, t4 a4) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2, .a3 = a3, .a4 = a4}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        result.ret = args.ret; \
        return result; \
    }

#define PROTECT_VOID_4(name, t1, t2, t3, t4) \
    typedef struct { int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; t3 a3; t4 a4; char dummy; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        name(p->a1, p->a2, p->a3, p->a4); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2, t3 a3, t4 a4) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2, .a3 = a3, .a4 = a4}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        return result; \
    }

#define PROTECT_5(type, name, t1, t2, t3, t4, t5) \
    typedef struct { type ret; int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; t3 a3; t4 a4; t5 a5; type ret; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        p->ret = name(p->a1, p->a2, p->a3, p->a4, p->a5); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2, .a3 = a3, .a4 = a4, .a5 = a5}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        result.ret = args.ret; \
        return result; \
    }

#define PROTECT_VOID_5(name, t1, t2, t3, t4, t5) \
    typedef struct { int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; t3 a3; t4 a4; t5 a5; char dummy; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        name(p->a1, p->a2, p->a3, p->a4, p->a5); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2, .a3 = a3, .a4 = a4, .a5 = a5}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        return result; \
    }

#define PROTECT_6(type, name, t1, t2, t3, t4, t5, t6) \
    typedef struct { type ret; int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; t3 a3; t4 a4; t5 a5; t6 a6; type ret; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        p->ret = name(p->a1, p->a2, p->a3, p->a4, p->a5, p->a6); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2, .a3 = a3, .a4 = a4, .a5 = a5, .a6 = a6}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        result.ret = args.ret; \
        return result; \
    }

#define PROTECT_VOID_6(name, t1, t2, t3, t4, t5, t6) \
    typedef struct { int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; t3 a3; t4 a4; t5 a5; t6 a6; char dummy; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        name(p->a1, p->a2, p->a3, p->a4, p->a5, p->a6); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2, .a3 = a3, .a4 = a4, .a5 = a5, .a6 = a6}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        return result; \
    }

#define PROTECT_7(type, name, t1, t2, t3, t4, t5, t6, t7) \
    typedef struct { type ret; int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; t3 a3; t4 a4; t5 a5; t6 a6; t7 a7; type ret; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        p->ret = name(p->a1, p->a2, p->a3, p->a4, p->a5, p->a6, p->a7); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6, t7 a7) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2, .a3 = a3, .a4 = a4, .a5 = a5, .a6 = a6, .a7 = a7}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        result.ret = args.ret; \
        return result; \
    }

#define PROTECT_VOID_7(name, t1, t2, t3, t4, t5, t6, t7) \
    typedef struct { int state; } protected_##name##_result; \
    struct protected_##name##_args { t1 a1; t2 a2; t3 a3; t4 a4; t5 a5; t6 a6; t7 a7; char dummy; }; \
    static VALUE protected_##name##_body(VALUE ptr) \
    { \
        struct protected_##name##_args *p = (struct protected_##name##_args *)ptr; \
        (void)p; \
        name(p->a1, p->a2, p->a3, p->a4, p->a5, p->a6, p->a7); \
        return Qnil; \
    } \
    static inline protected_##name##_result protected_##name(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6, t7 a7) \
    { \
        struct protected_##name##_args args = {.a1 = a1, .a2 = a2, .a3 = a3, .a4 = a4, .a5 = a5, .a6 = a6, .a7 = a7}; \
        protected_##name##_result result; \
        result.state = protected_call(protected_##name##_body, (VALUE)&args); \
        return result; \
    }

typedef VALUE (*protected_func_t)(VALUE);
typedef VALUE (*protected_rescue_func_t)(VALUE, VALUE);
typedef int (*protected_hash_foreach_func_t)(VALUE, VALUE, VALUE);

#if RUBY_API_VERSION_CODE >= 40100
#define PROTECTED_LEN_T rb_len_t
#else
#define PROTECTED_LEN_T long
#endif

PROTECT_1(int, RARRAY_LENINT, VALUE)
PROTECT_1(int, RSTRING_LENINT, VALUE)
PROTECT_1(VALUE, rb_Array, VALUE)
PROTECT_2(VALUE, rb_Complex, VALUE, VALUE)
PROTECT_1(VALUE, rb_Float, VALUE)
PROTECT_1(VALUE, rb_Integer, VALUE)
PROTECT_2(VALUE, rb_Rational, VALUE, VALUE)
PROTECT_1(VALUE, rb_String, VALUE)
PROTECT_VOID_3(rb_alias, VALUE, ID, ID)
PROTECT_VOID_2(rb_alias_variable, ID, ID)
PROTECT_1(VALUE, rb_any_to_s, VALUE)
PROTECT_3(VALUE, rb_apply, VALUE, ID, VALUE)
PROTECT_6(VALUE, rb_arithmetic_sequence_beg_len_step, VALUE, PROTECTED_LEN_T *, PROTECTED_LEN_T *, PROTECTED_LEN_T *, PROTECTED_LEN_T, int)
PROTECT_2(int, rb_arithmetic_sequence_extract, VALUE, rb_arithmetic_sequence_components_t *)
PROTECT_3(VALUE, rb_ary_aref, int, const VALUE *, VALUE)
PROTECT_2(VALUE, rb_ary_assoc, VALUE, VALUE)
PROTECT_3(VALUE, rb_ary_cat, VALUE, const VALUE *, PROTECTED_LEN_T)
PROTECT_1(VALUE, rb_ary_clear, VALUE)
PROTECT_2(VALUE, rb_ary_cmp, VALUE, VALUE)
PROTECT_2(VALUE, rb_ary_concat, VALUE, VALUE)
PROTECT_2(VALUE, rb_ary_delete, VALUE, VALUE)
PROTECT_2(VALUE, rb_ary_delete_at, VALUE, PROTECTED_LEN_T)
PROTECT_1(VALUE, rb_ary_dup, VALUE)
PROTECT_1(VALUE, rb_ary_each, VALUE)
PROTECT_2(VALUE, rb_ary_entry, VALUE, PROTECTED_LEN_T)
PROTECT_2(VALUE, rb_ary_includes, VALUE, VALUE)
PROTECT_2(VALUE, rb_ary_join, VALUE, VALUE)
PROTECT_VOID_1(rb_ary_modify, VALUE)
PROTECT_2(VALUE, rb_ary_plus, VALUE, VALUE)
PROTECT_1(VALUE, rb_ary_pop, VALUE)
PROTECT_2(VALUE, rb_ary_push, VALUE, VALUE)
PROTECT_2(VALUE, rb_ary_rassoc, VALUE, VALUE)
PROTECT_2(VALUE, rb_ary_replace, VALUE, VALUE)
PROTECT_2(VALUE, rb_ary_resize, VALUE, PROTECTED_LEN_T)
PROTECT_1(VALUE, rb_ary_resurrect, VALUE)
PROTECT_1(VALUE, rb_ary_reverse, VALUE)
PROTECT_2(VALUE, rb_ary_rotate, VALUE, PROTECTED_LEN_T)
PROTECT_2(VALUE, rb_ary_shared_with_p, VALUE, VALUE)
PROTECT_1(VALUE, rb_ary_shift, VALUE)
PROTECT_1(VALUE, rb_ary_sort, VALUE)
PROTECT_1(VALUE, rb_ary_sort_bang, VALUE)
PROTECT_VOID_3(rb_ary_store, VALUE, PROTECTED_LEN_T, VALUE)
PROTECT_3(VALUE, rb_ary_subseq, VALUE, PROTECTED_LEN_T, PROTECTED_LEN_T)
PROTECT_1(VALUE, rb_ary_to_ary, VALUE)
PROTECT_1(VALUE, rb_ary_to_s, VALUE)
PROTECT_2(VALUE, rb_ary_unshift, VALUE, VALUE)
PROTECT_2(VALUE, rb_assoc_new, VALUE, VALUE)
PROTECT_VOID_5(rb_attr, VALUE, ID, int, int, int)
PROTECT_2(VALUE, rb_autoload_load, VALUE, ID)
PROTECT_2(VALUE, rb_autoload_p, VALUE, ID)
PROTECT_1(double, rb_big2dbl, VALUE)
PROTECT_1(LONG_LONG, rb_big2ll, VALUE)
PROTECT_1(long, rb_big2long, VALUE)
PROTECT_2(VALUE, rb_big2str, VALUE, int)
PROTECT_1(unsigned LONG_LONG, rb_big2ull, VALUE)
PROTECT_1(unsigned long, rb_big2ulong, VALUE)
PROTECT_2(VALUE, rb_big_and, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_div, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_divmod, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_idiv, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_lshift, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_minus, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_modulo, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_mul, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_or, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_plus, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_pow, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_rshift, VALUE, VALUE)
PROTECT_2(VALUE, rb_big_xor, VALUE, VALUE)
PROTECT_0(VALUE, rb_binding_new)
PROTECT_6(VALUE, rb_block_call, VALUE, ID, int, const VALUE *, rb_block_call_func_t, VALUE)
PROTECT_7(VALUE, rb_block_call_kw, VALUE, ID, int, const VALUE *, rb_block_call_func_t, VALUE, int)
PROTECT_0(VALUE, rb_block_lambda)
PROTECT_0(VALUE, rb_block_proc)
PROTECT_2(VALUE, rb_call_super, int, const VALUE *)
PROTECT_3(VALUE, rb_call_super_kw, int, const VALUE *, int)
PROTECT_3(VALUE, rb_catch, const char *, rb_block_call_func_t, VALUE)
PROTECT_3(VALUE, rb_catch_obj, VALUE, rb_block_call_func_t, VALUE)
PROTECT_3(int, rb_check_arity, int, int, int)
PROTECT_1(VALUE, rb_check_array_type, VALUE)
PROTECT_4(VALUE, rb_check_convert_type, VALUE, int, const char *, const char *)
PROTECT_VOID_2(rb_check_copyable, VALUE, VALUE)
PROTECT_VOID_1(rb_check_frozen, VALUE)
PROTECT_VOID_1(rb_check_frozen_inline, VALUE)
PROTECT_4(VALUE, rb_check_funcall, VALUE, ID, int, const VALUE *)
PROTECT_5(VALUE, rb_check_funcall_kw, VALUE, ID, int, const VALUE *, int)
PROTECT_1(VALUE, rb_check_hash_type, VALUE)
PROTECT_1(ID, rb_check_id, VALUE *)
PROTECT_VOID_1(rb_check_inheritable, VALUE)
PROTECT_1(VALUE, rb_check_string_type, VALUE)
PROTECT_1(VALUE, rb_check_symbol, VALUE *)
PROTECT_1(VALUE, rb_check_to_float, VALUE)
PROTECT_1(VALUE, rb_check_to_int, VALUE)
PROTECT_2(VALUE, rb_check_to_integer, VALUE, const char *)
PROTECT_VOID_2(rb_check_type, VALUE, int)
PROTECT_2(void *, rb_check_typeddata, VALUE, const rb_data_type_t *)
PROTECT_1(VALUE, rb_class_attached_object, VALUE)
PROTECT_1(VALUE, rb_class_get_superclass, VALUE)
PROTECT_2(VALUE, rb_class_inherited_p, VALUE, VALUE)
PROTECT_3(VALUE, rb_class_instance_methods, int, const VALUE *, VALUE)
PROTECT_1(VALUE, rb_class_name, VALUE)
PROTECT_1(VALUE, rb_class_new, VALUE)
PROTECT_3(VALUE, rb_class_new_instance, int, const VALUE *, VALUE)
PROTECT_4(VALUE, rb_class_new_instance_kw, int, const VALUE *, VALUE, int)
PROTECT_3(VALUE, rb_class_new_instance_pass_kw, int, const VALUE *, VALUE)
PROTECT_1(VALUE, rb_class_path, VALUE)
PROTECT_3(VALUE, rb_class_private_instance_methods, int, const VALUE *, VALUE)
PROTECT_3(VALUE, rb_class_protected_instance_methods, int, const VALUE *, VALUE)
PROTECT_3(VALUE, rb_class_public_instance_methods, int, const VALUE *, VALUE)
PROTECT_1(VALUE, rb_class_subclasses, VALUE)
PROTECT_1(VALUE, rb_class_superclass, VALUE)
PROTECT_VOID_2(rb_cmperr, VALUE, VALUE)
PROTECT_3(int, rb_cmpint, VALUE, VALUE, VALUE)
PROTECT_1(VALUE, rb_complex_abs, VALUE)
PROTECT_1(VALUE, rb_complex_arg, VALUE)
PROTECT_1(VALUE, rb_complex_conjugate, VALUE)
PROTECT_2(VALUE, rb_complex_div, VALUE, VALUE)
PROTECT_1(VALUE, rb_complex_imag, VALUE)
PROTECT_2(VALUE, rb_complex_minus, VALUE, VALUE)
PROTECT_2(VALUE, rb_complex_mul, VALUE, VALUE)
PROTECT_2(VALUE, rb_complex_new, VALUE, VALUE)
PROTECT_2(VALUE, rb_complex_new_polar, VALUE, VALUE)
PROTECT_2(VALUE, rb_complex_plus, VALUE, VALUE)
PROTECT_2(VALUE, rb_complex_pow, VALUE, VALUE)
PROTECT_2(VALUE, rb_complex_raw, VALUE, VALUE)
PROTECT_1(VALUE, rb_complex_real, VALUE)
PROTECT_1(VALUE, rb_complex_uminus, VALUE)
PROTECT_2(int, rb_const_defined, VALUE, ID)
PROTECT_2(int, rb_const_defined_at, VALUE, ID)
PROTECT_2(VALUE, rb_const_get, VALUE, ID)
PROTECT_2(VALUE, rb_const_get_at, VALUE, ID)
PROTECT_2(VALUE, rb_const_get_from, VALUE, ID)
PROTECT_2(VALUE, rb_const_remove, VALUE, ID)
PROTECT_VOID_3(rb_const_set, VALUE, ID, VALUE)
PROTECT_4(VALUE, rb_convert_type, VALUE, int, const char *, const char *)
PROTECT_2(VALUE, rb_cstr2inum, const char *, int)
PROTECT_3(VALUE, rb_cstr_to_inum, const char *, int, int)
PROTECT_2(VALUE, rb_cv_get, VALUE, const char *)
PROTECT_VOID_3(rb_cv_set, VALUE, const char *, VALUE)
PROTECT_2(VALUE, rb_cvar_defined, VALUE, ID)
PROTECT_3(VALUE, rb_cvar_find, VALUE, ID, VALUE *)
PROTECT_2(VALUE, rb_cvar_get, VALUE, ID)
PROTECT_VOID_3(rb_cvar_set, VALUE, ID, VALUE)
PROTECT_2(VALUE, rb_dbl_complex_new, double, double)
PROTECT_VOID_3(rb_define_alias, VALUE, const char *, const char *)
PROTECT_VOID_4(rb_define_attr, VALUE, const char *, int, int)
PROTECT_2(VALUE, rb_define_class, const char *, VALUE)
PROTECT_2(VALUE, rb_define_class_id, ID, VALUE)
PROTECT_3(VALUE, rb_define_class_id_under, VALUE, ID, VALUE)
PROTECT_3(VALUE, rb_define_class_under, VALUE, const char *, VALUE)
PROTECT_VOID_3(rb_define_class_variable, VALUE, const char *, VALUE)
PROTECT_VOID_3(rb_define_const, VALUE, const char *, VALUE)
PROTECT_2(VALUE, rb_define_finalizer, VALUE, VALUE)
PROTECT_VOID_2(rb_define_global_const, const char *, VALUE)
PROTECT_1(VALUE, rb_define_module, const char *)
PROTECT_1(VALUE, rb_define_module_id, ID)
PROTECT_2(VALUE, rb_define_module_id_under, VALUE, ID)
PROTECT_2(VALUE, rb_define_module_under, VALUE, const char *)
PROTECT_VOID_2(rb_deprecate_constant, VALUE, const char *)
PROTECT_0(VALUE, rb_dir_getwd)
PROTECT_1(VALUE, rb_each, VALUE)
PROTECT_4(VALUE, rb_ensure, protected_func_t, VALUE, protected_func_t, VALUE)
PROTECT_2(VALUE, rb_enum_values_pack, int, const VALUE *)
PROTECT_4(VALUE, rb_enumeratorize, VALUE, VALUE, int, const VALUE *)
PROTECT_5(VALUE, rb_enumeratorize_with_size, VALUE, VALUE, int, const VALUE *, rb_enumerator_size_func *)
PROTECT_6(VALUE, rb_enumeratorize_with_size_kw, VALUE, VALUE, int, const VALUE *, rb_enumerator_size_func *, int)
PROTECT_2(int, rb_eql, VALUE, VALUE)
PROTECT_2(VALUE, rb_equal, VALUE, VALUE)
PROTECT_VOID_3(rb_error_arity, int, int, int)
PROTECT_VOID_1(rb_error_frozen, const char *)
PROTECT_VOID_1(rb_error_frozen_object, VALUE)
PROTECT_1(VALUE, rb_eval_string, const char *)
PROTECT_VOID_1(rb_exc_fatal, VALUE)
PROTECT_2(VALUE, rb_exc_new_cstr, VALUE, const char *)
PROTECT_2(VALUE, rb_exc_new_str, VALUE, VALUE)
PROTECT_VOID_1(rb_exc_raise, VALUE)
PROTECT_VOID_1(rb_exit, int)
PROTECT_VOID_2(rb_extend_object, VALUE, VALUE)
PROTECT_1(VALUE, rb_fiber_alive_p, VALUE)
PROTECT_0(VALUE, rb_fiber_current)
PROTECT_2(VALUE, rb_fiber_new, rb_block_call_func_t, VALUE)
PROTECT_3(VALUE, rb_fiber_new_storage, rb_block_call_func_t, VALUE, VALUE)
PROTECT_3(VALUE, rb_fiber_raise, VALUE, int, VALUE *)
PROTECT_3(VALUE, rb_fiber_resume, VALUE, int, const VALUE *)
PROTECT_4(VALUE, rb_fiber_resume_kw, VALUE, int, const VALUE *, int)
PROTECT_3(VALUE, rb_fiber_transfer, VALUE, int, const VALUE *)
PROTECT_4(VALUE, rb_fiber_transfer_kw, VALUE, int, const VALUE *, int)
PROTECT_2(VALUE, rb_fiber_yield, int, const VALUE *)
PROTECT_3(VALUE, rb_fiber_yield_kw, int, const VALUE *, int)
PROTECT_1(VALUE, rb_flt_rationalize, VALUE)
PROTECT_2(VALUE, rb_flt_rationalize_with_prec, VALUE, VALUE)
PROTECT_4(VALUE, rb_funcall_passing_block, VALUE, ID, int, const VALUE *)
PROTECT_5(VALUE, rb_funcall_passing_block_kw, VALUE, ID, int, const VALUE *, int)
PROTECT_5(VALUE, rb_funcall_with_block, VALUE, ID, int, const VALUE *, VALUE)
PROTECT_6(VALUE, rb_funcall_with_block_kw, VALUE, ID, int, const VALUE *, VALUE, int)
PROTECT_4(VALUE, rb_funcallv, VALUE, ID, int, const VALUE *)
PROTECT_5(VALUE, rb_funcallv_kw, VALUE, ID, int, const VALUE *, int)
PROTECT_4(VALUE, rb_funcallv_public, VALUE, ID, int, const VALUE *)
PROTECT_5(VALUE, rb_funcallv_public_kw, VALUE, ID, int, const VALUE *, int)
PROTECT_1(VALUE, rb_get_path, VALUE)
PROTECT_0(VALUE, rb_gets)
PROTECT_1(VALUE, rb_gv_get, const char *)
PROTECT_2(VALUE, rb_gv_set, const char *, VALUE)
PROTECT_1(VALUE, rb_hash, VALUE)
PROTECT_2(VALUE, rb_hash_aref, VALUE, VALUE)
PROTECT_3(VALUE, rb_hash_aset, VALUE, VALUE, VALUE)
PROTECT_1(VALUE, rb_hash_clear, VALUE)
PROTECT_2(VALUE, rb_hash_delete, VALUE, VALUE)
PROTECT_1(VALUE, rb_hash_delete_if, VALUE)
PROTECT_1(VALUE, rb_hash_dup, VALUE)
PROTECT_2(VALUE, rb_hash_fetch, VALUE, VALUE)
PROTECT_VOID_3(rb_hash_foreach, VALUE, protected_hash_foreach_func_t, VALUE)
PROTECT_2(VALUE, rb_hash_lookup, VALUE, VALUE)
PROTECT_3(VALUE, rb_hash_lookup2, VALUE, VALUE, VALUE)
PROTECT_2(VALUE, rb_hash_set_ifnone, VALUE, VALUE)
PROTECT_3(VALUE, rb_hash_update_by, VALUE, VALUE, rb_hash_update_func *)
PROTECT_1(ID, rb_id_attrset, ID)
PROTECT_VOID_2(rb_include_module, VALUE, VALUE)
PROTECT_1(VALUE, rb_inspect, VALUE)
PROTECT_VOID_0(rb_interrupt)
PROTECT_VOID_2(rb_invalid_str, const char *, const char *)
PROTECT_2(VALUE, rb_io_addstr, VALUE, VALUE)
PROTECT_1(VALUE, rb_io_ascii8bit_binmode, VALUE)
PROTECT_1(VALUE, rb_io_binmode, VALUE)
PROTECT_1(VALUE, rb_io_close, VALUE)
PROTECT_1(VALUE, rb_io_eof, VALUE)
PROTECT_3(VALUE, rb_io_fdopen, int, int, const char *)
PROTECT_1(VALUE, rb_io_flush, VALUE)
PROTECT_1(VALUE, rb_io_getbyte, VALUE)
PROTECT_1(VALUE, rb_io_gets, VALUE)
PROTECT_3(VALUE, rb_io_print, int, const VALUE *, VALUE)
PROTECT_3(VALUE, rb_io_printf, int, const VALUE *, VALUE)
PROTECT_3(VALUE, rb_io_puts, int, const VALUE *, VALUE)
PROTECT_2(VALUE, rb_io_ungetbyte, VALUE, VALUE)
PROTECT_2(VALUE, rb_io_ungetc, VALUE, VALUE)
PROTECT_2(VALUE, rb_io_write, VALUE, VALUE)
PROTECT_VOID_0(rb_iter_break)
PROTECT_VOID_1(rb_iter_break_value, VALUE)
PROTECT_2(VALUE, rb_iv_get, VALUE, const char *)
PROTECT_3(VALUE, rb_iv_set, VALUE, const char *, VALUE)
PROTECT_2(VALUE, rb_ivar_defined, VALUE, ID)
PROTECT_2(VALUE, rb_ivar_get, VALUE, ID)
PROTECT_3(VALUE, rb_ivar_set, VALUE, ID, VALUE)
PROTECT_VOID_1(rb_jump_tag, int)
PROTECT_VOID_2(rb_load, VALUE, int)
PROTECT_1(int, rb_long2int_inline, long)
PROTECT_2(VALUE, rb_marshal_dump, VALUE, VALUE)
PROTECT_1(VALUE, rb_marshal_load, VALUE)
PROTECT_VOID_1(rb_match_busy, VALUE)
PROTECT_3(int, rb_method_boundp, VALUE, ID, int)
PROTECT_3(VALUE, rb_method_call, int, const VALUE *, VALUE)
PROTECT_4(VALUE, rb_method_call_kw, int, const VALUE *, VALUE, int)
PROTECT_4(VALUE, rb_method_call_with_block, int, const VALUE *, VALUE, VALUE)
PROTECT_5(VALUE, rb_method_call_with_block_kw, int, const VALUE *, VALUE, VALUE, int)
PROTECT_1(VALUE, rb_mod_ancestors, VALUE)
PROTECT_3(VALUE, rb_mod_class_variables, int, const VALUE *, VALUE)
PROTECT_3(VALUE, rb_mod_constants, int, const VALUE *, VALUE)
PROTECT_2(VALUE, rb_mod_include_p, VALUE, VALUE)
PROTECT_1(VALUE, rb_mod_included_modules, VALUE)
PROTECT_2(VALUE, rb_mod_init_copy, VALUE, VALUE)
PROTECT_2(int, rb_mod_method_arity, VALUE, ID)
PROTECT_3(VALUE, rb_mod_module_eval, int, const VALUE *, VALUE)
PROTECT_3(VALUE, rb_mod_module_exec, int, const VALUE *, VALUE)
PROTECT_1(VALUE, rb_mod_name, VALUE)
PROTECT_2(VALUE, rb_mod_remove_const, VALUE, VALUE)
PROTECT_2(VALUE, rb_mod_remove_cvar, VALUE, VALUE)
PROTECT_VOID_2(rb_mod_sys_fail, VALUE, const char *)
PROTECT_VOID_2(rb_mod_sys_fail_str, VALUE, VALUE)
PROTECT_VOID_3(rb_mod_syserr_fail, VALUE, int, const char *)
PROTECT_VOID_3(rb_mod_syserr_fail_str, VALUE, int, VALUE)
PROTECT_VOID_1(rb_must_asciicompat, VALUE)
PROTECT_1(VALUE, rb_mutex_lock, VALUE)
PROTECT_2(VALUE, rb_mutex_sleep, VALUE, VALUE)
PROTECT_3(VALUE, rb_mutex_synchronize, VALUE, protected_func_t, VALUE)
PROTECT_1(VALUE, rb_mutex_trylock, VALUE)
PROTECT_1(VALUE, rb_mutex_unlock, VALUE)
PROTECT_VOID_0(rb_need_block)
PROTECT_VOID_0(rb_notimplement)
PROTECT_1(char, rb_num2char_inline, VALUE)
PROTECT_1(double, rb_num2dbl, VALUE)
PROTECT_1(VALUE, rb_num2fix, VALUE)
PROTECT_1(long, rb_num2int, VALUE)
PROTECT_1(int, rb_num2int_inline, VALUE)
PROTECT_1(LONG_LONG, rb_num2ll, VALUE)
PROTECT_1(LONG_LONG, rb_num2ll_inline, VALUE)
PROTECT_1(long, rb_num2long, VALUE)
PROTECT_1(long, rb_num2long_inline, VALUE)
PROTECT_1(short, rb_num2short, VALUE)
PROTECT_1(short, rb_num2short_inline, VALUE)
PROTECT_1(unsigned long, rb_num2uint, VALUE)
PROTECT_1(unsigned LONG_LONG, rb_num2ull, VALUE)
PROTECT_1(unsigned LONG_LONG, rb_num2ull_inline, VALUE)
PROTECT_1(unsigned long, rb_num2ulong, VALUE)
PROTECT_1(unsigned long, rb_num2ulong_inline, VALUE)
PROTECT_1(unsigned short, rb_num2ushort, VALUE)
PROTECT_3(VALUE, rb_num_coerce_bin, VALUE, VALUE, ID)
PROTECT_3(VALUE, rb_num_coerce_bit, VALUE, VALUE, ID)
PROTECT_3(VALUE, rb_num_coerce_cmp, VALUE, VALUE, ID)
PROTECT_3(VALUE, rb_num_coerce_relop, VALUE, VALUE, ID)
PROTECT_VOID_0(rb_num_zerodiv)
PROTECT_1(VALUE, rb_obj_alloc, VALUE)
PROTECT_1(VALUE, rb_obj_as_string, VALUE)
PROTECT_VOID_3(rb_obj_call_init, VALUE, int, const VALUE *)
PROTECT_VOID_4(rb_obj_call_init_kw, VALUE, int, const VALUE *, int)
PROTECT_1(VALUE, rb_obj_clone, VALUE)
PROTECT_1(VALUE, rb_obj_dup, VALUE)
PROTECT_1(VALUE, rb_obj_freeze, VALUE)
PROTECT_1(VALUE, rb_obj_frozen_p, VALUE)
PROTECT_1(VALUE, rb_obj_id, VALUE)
PROTECT_2(VALUE, rb_obj_init_copy, VALUE, VALUE)
PROTECT_3(VALUE, rb_obj_instance_eval, int, const VALUE *, VALUE)
PROTECT_3(VALUE, rb_obj_instance_exec, int, const VALUE *, VALUE)
PROTECT_1(VALUE, rb_obj_instance_variables, VALUE)
PROTECT_2(VALUE, rb_obj_method, VALUE, VALUE)
PROTECT_2(int, rb_obj_method_arity, VALUE, ID)
PROTECT_2(VALUE, rb_obj_remove_instance_variable, VALUE, VALUE)
PROTECT_3(int, rb_obj_respond_to, VALUE, ID, int)
PROTECT_3(VALUE, rb_obj_singleton_methods, int, const VALUE *, VALUE)
PROTECT_VOID_1(rb_out_of_int, long)
PROTECT_VOID_1(rb_p, VALUE)
PROTECT_1(VALUE, rb_path2class, const char *)
PROTECT_1(VALUE, rb_path_to_class, VALUE)
PROTECT_VOID_2(rb_prepend_module, VALUE, VALUE)
PROTECT_1(int, rb_proc_arity, VALUE)
PROTECT_2(VALUE, rb_proc_call, VALUE, VALUE)
PROTECT_3(VALUE, rb_proc_call_kw, VALUE, VALUE, int)
PROTECT_4(VALUE, rb_proc_call_with_block, VALUE, int, const VALUE *, VALUE)
PROTECT_5(VALUE, rb_proc_call_with_block_kw, VALUE, int, const VALUE *, VALUE, int)
PROTECT_2(VALUE, rb_proc_new, rb_block_call_func_t, VALUE)
PROTECT_1(VALUE, rb_proc_times, VALUE)
PROTECT_2(VALUE, rb_process_status_wait, pid_t, int)
PROTECT_5(VALUE, rb_range_beg_len, VALUE, PROTECTED_LEN_T *, PROTECTED_LEN_T *, PROTECTED_LEN_T, int)
PROTECT_3(VALUE, rb_range_new, VALUE, VALUE, int)
PROTECT_4(int, rb_range_values, VALUE, VALUE *, VALUE *, int *)
PROTECT_1(VALUE, rb_rational_den, VALUE)
PROTECT_2(VALUE, rb_rational_new, VALUE, VALUE)
PROTECT_1(VALUE, rb_rational_num, VALUE)
PROTECT_2(VALUE, rb_rational_raw, VALUE, VALUE)
PROTECT_VOID_2(rb_readwrite_sys_fail, enum rb_io_wait_readwrite, const char *)
PROTECT_VOID_3(rb_readwrite_syserr_fail, enum rb_io_wait_readwrite, int, const char *)
PROTECT_2(int, rb_reg_backref_number, VALUE, VALUE)
PROTECT_3(VALUE, rb_reg_init_str, VALUE, VALUE, int)
PROTECT_1(VALUE, rb_reg_last_match, VALUE)
PROTECT_2(VALUE, rb_reg_match, VALUE, VALUE)
PROTECT_1(VALUE, rb_reg_match2, VALUE)
PROTECT_1(VALUE, rb_reg_match_last, VALUE)
PROTECT_1(VALUE, rb_reg_match_post, VALUE)
PROTECT_1(VALUE, rb_reg_match_pre, VALUE)
PROTECT_3(VALUE, rb_reg_new, const char *, PROTECTED_LEN_T, int)
PROTECT_2(VALUE, rb_reg_new_str, VALUE, int)
PROTECT_2(VALUE, rb_reg_nth_defined, int, VALUE)
PROTECT_2(VALUE, rb_reg_nth_match, int, VALUE)
PROTECT_1(int, rb_reg_options, VALUE)
PROTECT_VOID_2(rb_remove_method, VALUE, const char *)
PROTECT_VOID_2(rb_remove_method_id, VALUE, ID)
PROTECT_1(VALUE, rb_require, const char *)
PROTECT_1(VALUE, rb_require_string, VALUE)
PROTECT_4(VALUE, rb_rescue, protected_func_t, VALUE, protected_rescue_func_t, VALUE)
PROTECT_2(int, rb_respond_to, VALUE, ID)
PROTECT_VOID_3(rb_set_class_path, VALUE, VALUE, const char *)
PROTECT_VOID_3(rb_set_class_path_string, VALUE, VALUE, VALUE)
PROTECT_1(VALUE, rb_singleton_class, VALUE)
PROTECT_VOID_2(rb_singleton_class_attached, VALUE, VALUE)
PROTECT_1(VALUE, rb_singleton_class_clone, VALUE)
PROTECT_2(VALUE, rb_str2inum, VALUE, int)
PROTECT_2(VALUE, rb_str_append, VALUE, VALUE)
PROTECT_2(VALUE, rb_str_buf_append, VALUE, VALUE)
PROTECT_3(VALUE, rb_str_buf_cat, VALUE, const char *, PROTECTED_LEN_T)
PROTECT_2(VALUE, rb_str_buf_cat2, VALUE, const char *)
PROTECT_2(VALUE, rb_str_buf_cat_ascii, VALUE, const char *)
PROTECT_1(VALUE, rb_str_buf_new_cstr, const char *)
PROTECT_3(VALUE, rb_str_cat, VALUE, const char *, PROTECTED_LEN_T)
PROTECT_2(VALUE, rb_str_cat2, VALUE, const char *)
PROTECT_2(VALUE, rb_str_cat_cstr, VALUE, const char *)
PROTECT_2(int, rb_str_cmp, VALUE, VALUE)
PROTECT_2(VALUE, rb_str_concat, VALUE, VALUE)
PROTECT_2(VALUE, rb_str_drop_bytes, VALUE, PROTECTED_LEN_T)
PROTECT_1(VALUE, rb_str_dump, VALUE)
PROTECT_1(VALUE, rb_str_dup, VALUE)
PROTECT_1(VALUE, rb_str_dup_frozen, VALUE)
PROTECT_2(VALUE, rb_str_ellipsize, VALUE, PROTECTED_LEN_T)
PROTECT_1(VALUE, rb_str_encode_ospath, VALUE)
PROTECT_2(VALUE, rb_str_equal, VALUE, VALUE)
PROTECT_3(VALUE, rb_str_format, int, const VALUE *, VALUE)
PROTECT_1(VALUE, rb_str_inspect, VALUE)
PROTECT_1(VALUE, rb_str_intern, VALUE)
PROTECT_1(VALUE, rb_str_length, VALUE)
PROTECT_VOID_1(rb_str_modify, VALUE)
PROTECT_VOID_2(rb_str_modify_expand, VALUE, PROTECTED_LEN_T)
PROTECT_2(PROTECTED_LEN_T, rb_str_offset, VALUE, PROTECTED_LEN_T)
PROTECT_2(VALUE, rb_str_plus, VALUE, VALUE)
PROTECT_2(VALUE, rb_str_replace, VALUE, VALUE)
PROTECT_2(VALUE, rb_str_resize, VALUE, PROTECTED_LEN_T)
PROTECT_1(VALUE, rb_str_resurrect, VALUE)
PROTECT_2(VALUE, rb_str_scrub, VALUE, VALUE)
PROTECT_VOID_2(rb_str_set_len, VALUE, PROTECTED_LEN_T)
PROTECT_VOID_2(rb_str_shared_replace, VALUE, VALUE)
PROTECT_2(VALUE, rb_str_split, VALUE, const char *)
PROTECT_2(PROTECTED_LEN_T, rb_str_sublen, VALUE, PROTECTED_LEN_T)
PROTECT_3(char *, rb_str_subpos, VALUE, PROTECTED_LEN_T, PROTECTED_LEN_T *)
PROTECT_3(VALUE, rb_str_subseq, VALUE, PROTECTED_LEN_T, PROTECTED_LEN_T)
PROTECT_3(VALUE, rb_str_substr, VALUE, PROTECTED_LEN_T, PROTECTED_LEN_T)
PROTECT_1(VALUE, rb_str_succ, VALUE)
PROTECT_2(VALUE, rb_str_times, VALUE, VALUE)
PROTECT_2(double, rb_str_to_dbl, VALUE, int)
PROTECT_1(VALUE, rb_str_to_interned_str, VALUE)
PROTECT_3(VALUE, rb_str_to_inum, VALUE, int, int)
PROTECT_1(VALUE, rb_str_to_str, VALUE)
PROTECT_VOID_4(rb_str_update, VALUE, PROTECTED_LEN_T, PROTECTED_LEN_T, VALUE)
PROTECT_1(VALUE, rb_string_value, VALUE *)
PROTECT_1(char *, rb_string_value_cstr, VALUE *)
PROTECT_1(char *, rb_string_value_ptr, VALUE *)
PROTECT_2(VALUE, rb_struct_alloc, VALUE, VALUE)
PROTECT_2(VALUE, rb_struct_aref, VALUE, VALUE)
PROTECT_3(VALUE, rb_struct_aset, VALUE, VALUE, VALUE)
PROTECT_2(VALUE, rb_struct_getmember, VALUE, ID)
PROTECT_2(VALUE, rb_struct_initialize, VALUE, VALUE)
PROTECT_1(VALUE, rb_struct_members, VALUE)
PROTECT_1(VALUE, rb_struct_s_members, VALUE)
PROTECT_1(VALUE, rb_struct_size, VALUE)
PROTECT_1(VALUE, rb_sym_to_s, VALUE)
PROTECT_VOID_1(rb_sys_fail, const char *)
PROTECT_VOID_1(rb_sys_fail_str, VALUE)
PROTECT_VOID_2(rb_syserr_fail, int, const char *)
PROTECT_VOID_2(rb_syserr_fail_str, int, VALUE)
PROTECT_2(VALUE, rb_syserr_new, int, const char *)
PROTECT_2(VALUE, rb_syserr_new_str, int, VALUE)
PROTECT_VOID_0(rb_thread_check_ints)
PROTECT_1(int, rb_thread_interrupted, VALUE)
PROTECT_1(VALUE, rb_thread_kill, VALUE)
PROTECT_1(VALUE, rb_thread_run, VALUE)
PROTECT_VOID_1(rb_thread_sleep, int)
PROTECT_VOID_0(rb_thread_sleep_deadly)
PROTECT_VOID_0(rb_thread_sleep_forever)
PROTECT_0(VALUE, rb_thread_stop)
PROTECT_VOID_1(rb_thread_wait_for, struct timeval)
PROTECT_1(VALUE, rb_thread_wakeup, VALUE)
PROTECT_1(VALUE, rb_thread_wakeup_alive, VALUE)
PROTECT_VOID_2(rb_throw, const char *, VALUE)
PROTECT_VOID_2(rb_throw_obj, VALUE, VALUE)
PROTECT_1(struct timeval, rb_time_interval, VALUE)
PROTECT_2(VALUE, rb_time_num_new, VALUE, VALUE)
PROTECT_1(struct timespec, rb_time_timespec, VALUE)
PROTECT_1(struct timespec, rb_time_timespec_interval, VALUE)
PROTECT_1(struct timeval, rb_time_timeval, VALUE)
PROTECT_1(VALUE, rb_time_utc_offset, VALUE)
PROTECT_1(VALUE, rb_to_float, VALUE)
PROTECT_1(ID, rb_to_id, VALUE)
PROTECT_1(VALUE, rb_to_int, VALUE)
PROTECT_1(VALUE, rb_to_symbol, VALUE)
PROTECT_VOID_2(rb_undef, VALUE, ID)
PROTECT_VOID_2(rb_undef_method, VALUE, const char *)
PROTECT_VOID_2(rb_unexpected_type, VALUE, int)
PROTECT_1(VALUE, rb_yield, VALUE)
PROTECT_5(VALUE, rb_yield_block, VALUE, VALUE, int, const VALUE *, VALUE)
PROTECT_1(VALUE, rb_yield_splat, VALUE)
PROTECT_2(VALUE, rb_yield_splat_kw, VALUE, int)
PROTECT_2(VALUE, rb_yield_values2, int, const VALUE *)
PROTECT_3(VALUE, rb_yield_values_kw, int, const VALUE *, int)

#if RUBY_API_VERSION_CODE >= 40000
typedef int (*protected_set_foreach_func_t)(VALUE, VALUE);
PROTECT_2(_Bool, rb_set_add, VALUE, VALUE)
PROTECT_1(VALUE, rb_set_clear, VALUE)
PROTECT_2(_Bool, rb_set_delete, VALUE, VALUE)
PROTECT_VOID_3(rb_set_foreach, VALUE, protected_set_foreach_func_t, VALUE)
PROTECT_2(_Bool, rb_set_lookup, VALUE, VALUE)
#endif

#if RUBY_API_VERSION_CODE >= 40100
PROTECT_VOID_1(rb_out_of_long, long)
PROTECT_3(VALUE, rb_process_status_for, pid_t, int, int)
PROTECT_VOID_2(rb_unexpected_object_type, VALUE, const char *)
PROTECT_VOID_2(rb_unexpected_typeddata, const rb_data_type_t *, const rb_data_type_t *)
#endif

#endif /* GO_GEM_PROTECTED_FUNCTION_H */
