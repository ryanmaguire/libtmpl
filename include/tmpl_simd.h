#ifndef TMPL_SIMD_H
#define TMPL_SIMD_H

#include <libtmpl/include/tmpl_config.h>
#include <libtmpl/include/tmpl_attributes.h>

#if TMPL_USE_SIMD_FAST_MATH == 1

#include <libtmpl/include/helper/tmpl_to_string.h>

#define TMPL_SIMD_NAME(name) name##_SIMD

#define TMPL_SIMD_SCALAR_DBL_DECL(function)                                    \
_Pragma(                                                                       \
    TMPL_TO_STRING(                                                            \
        omp declare variant(function##_SIMD) match(construct={simd})           \
    )                                                                          \
)                                                                              \
TMPL_CONST_FUNC                                                                \
TMPL_ALWAYS_INLINE                                                             \
static double                                                                  \
function##_Scalar(const double x)                                              \
TMPL_UNSEQUENCED

#if __GNUC__ == 14 && defined(__OPTIMIZE__)
#define TMPL_SIMD_DBL_CLONE(function)                                          \
[[gnu::noinline, gnu::used]]                                                   \
double                                                                         \
function(const double x)                                                       \
{                                                                              \
    const double y = x;                                                        \
                                                                               \
    if (__builtin_object_size(__builtin_constant_p(y) ? &y : &x, 0) != sizeof(x))\
        return function##_SIMD(y);                                             \
    return function##_Scalar(x);                                               \
}
#else
#define TMPL_SIMD_DBL_CLONE(function)                                          \
__attribute__((noinline, used))                                                \
double                                                                         \
function(const double x)                                                       \
{                                                                              \
    return function##_Scalar(x);                                               \
}
#endif

#else

#define TMPL_SIMD_SCALAR_DBL_DECL(function)                                    \
TMPL_CONST_FUNC                                                                \
double                                                                         \
function(const double x)                                                       \
TMPL_UNSEQUENCED

#define TMPL_SIMD_DBL_CLONE(function)

#endif

#endif
