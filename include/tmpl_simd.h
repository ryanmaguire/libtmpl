/******************************************************************************
 *                                  LICENSE                                   *
 ******************************************************************************
 *  This file is part of libtmpl.                                             *
 *                                                                            *
 *  libtmpl is free software: you can redistribute it and/or modify           *
 *  it under the terms of the GNU General Public License as published by      *
 *  the Free Software Foundation, either version 3 of the License, or         *
 *  (at your option) any later version.                                       *
 *                                                                            *
 *  libtmpl is distributed in the hope that it will be useful,                *
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of            *
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the             *
 *  GNU General Public License for more details.                              *
 *                                                                            *
 *  You should have received a copy of the GNU General Public License         *
 *  along with libtmpl.  If not, see <https://www.gnu.org/licenses/>.         *
 ******************************************************************************
 *                                 tmpl_simd                                  *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Provides macros for creating SIMD clones of functions.                *
 ******************************************************************************
 *                                DEPENDENCIES                                *
 ******************************************************************************
 *  1.) tmpl_config.h:                                                        *
 *          Header file containing the TMPL_USE_SIMD_FAST_MATH macro.         *
 *  2.) tmpl_attributes.h:                                                    *
 *          Header with macros for C23 attributes on supported compilers.     *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       December 23, 2026                                             *
 ******************************************************************************/

/*  Include guard to prevent including this file twice.                       */
#ifndef TMPL_SIMD_H
#define TMPL_SIMD_H

/*  TMPL_USE_SIMD_FAST_MATH and TMPL_ALWAYS_INLINE are found here.            */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Only create SIMD clones if SIMD fast math was requested.                  */
#if TMPL_USE_SIMD_FAST_MATH == 1

/*  SIMD clones are supported for GCC 14 and higher. Without optimizations    *
 *  nothing is vectorized and the scalar version is used instead.             */
#if !defined(__clang__) && defined(__OPTIMIZE__) && __GNUC__ >= 14

/*  Macro for checking if a SIMD clone is currently being used. Inside a SIMD *
 *  clone the size of a primitive type such as double becomes a multiple of   *
 *  its true size. Declaring double y = x and then comparing the size of y    *
 *  with the size of x allows us to to determine if the function body is      *
 *  currently executing inside a SIMD clone or the scalar version.            */
#define TMPL_IS_SIMD_CLONE(x, y)                                               \
    (__builtin_object_size(__builtin_constant_p(y) ? &y : &x, 0) > sizeof(x))

/*  Attributes needed for the function that is being cloned.                  *
 *      noinline:                                                             *
 *          With LTO the scalar function may be inlined into a for-loop, and  *
 *          then the SIMD clones are never used.                              *
 *      used:                                                                 *
 *          Keeps the function exported. This ensures SIMD clones are made.   *
 *      flatten:                                                              *
 *          Inline all helper / auxiliary functions.                          *
 *      no-tree-vrp:                                                          *
 *          A clone is a loop over the lanes. With 2 lanes (_ZGVbN2v) value   *
 *          range propagation replaces the loop counter with constants, and   *
 *          GCC is then unable to vectorize the loop. Since the function is   *
 *          never inlined, LTO does not discard this setting.                 */
#define TMPL_SIMD_CLONE_ATTRIBUTES                                             \
    __attribute__((noinline, used, flatten, optimize("no-tree-vrp")))

#else
/*  Else for GCC 14+ with optimizations enabled.                              */

/*  Clang does not create SIMD clones, it only declares them, and older       *
 *  versions of GCC have not been tested. Use the scalar version.             */
#define TMPL_IS_SIMD_CLONE(x, y) 0

/*  MSVC does not have GNU attributes.                                        */
#if defined(__GNUC__) || defined(__clang__)
#define TMPL_SIMD_CLONE_ATTRIBUTES __attribute__((noinline, used))
#else
#define TMPL_SIMD_CLONE_ATTRIBUTES
#endif

#endif
/*  End of GCC 14+ with optimizations enabled.                                */

/*  Declares the branching version of a function double -> double.            */
#define TMPL_SIMD_SCALAR_DBL_DECL(function)                                    \
TMPL_CONST_FUNC                                                                \
TMPL_ALWAYS_INLINE                                                             \
static double                                                                  \
function##_Scalar(const double x)                                              \
TMPL_UNSEQUENCED

/*  Defines the main function. This calls either the scalar version or one of *
 *  the SIMD clones.                                                          */
#define TMPL_SIMD_DBL_CLONE(function)                                          \
TMPL_SIMD_DECL                                                                 \
TMPL_CONST_FUNC                                                                \
TMPL_SIMD_CLONE_ATTRIBUTES                                                     \
double                                                                         \
function(const double x)                                                       \
TMPL_UNSEQUENCED                                                               \
{                                                                              \
    const double y = x;                                                        \
    if (TMPL_IS_SIMD_CLONE(x, y))                                              \
        return function##_SIMD(y);                                             \
    return function##_Scalar(x);                                               \
}

#else
/*  Else for #if TMPL_USE_SIMD_FAST_MATH == 1.                                */

/*  Without SIMD fast math there is only one version, the scalar one.         */
#define TMPL_SIMD_SCALAR_DBL_DECL(function)                                    \
TMPL_CONST_FUNC                                                                \
double                                                                         \
function(const double x)                                                       \
TMPL_UNSEQUENCED

#define TMPL_SIMD_DBL_CLONE(function)

#endif
/*  End of #if TMPL_USE_SIMD_FAST_MATH == 1.                                  */

#endif
/*  End of include guard.                                                     */
