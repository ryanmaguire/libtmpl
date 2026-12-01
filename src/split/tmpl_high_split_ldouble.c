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
 *                           tmpl_high_split_ldouble                          *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Retrieves the higher order bits of a long double by splitting.        *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_LDouble_High_Split                                               *
 *  Purpose:                                                                  *
 *      Returns the input x rounded to its higher order bits.                 *
 *  Arguments:                                                                *
 *      x (const long double):                                                *
 *          A real number.                                                    *
 *      splitter (const long double):                                         *
 *          The splitting factor. This will most likely be 2^n + 1, where you *
 *          want the higher 64 - n bits to be returned, assuming long double  *
 *          has 63 bits in the mantissa. For quadruple it is 113 - n, and for *
 *          double and double-double it is 53 - n. Note, if long double is    *
 *          implemented using the IBM double-double style, then this argument *
 *          is declared double, and not long double.                          *
 *  Output:                                                                   *
 *      xhi (long double):                                                    *
 *          The high part of x.                                               *
 *  Called Functions:                                                         *
 *      src/split/                                                            *
 *          tmpl_Double_High_Split:                                           *
 *              Splits a double. Only needed with 128-bit double-double.      *
 *  Method:                                                                   *
 *      For all implementations besides double-double, we have:               *
 *                                                                            *
 *          xhi = (splitter * x) - ((splitter * x) - x)                       *
 *                                                                            *
 *      If (floating-point) arithmetic were associative, this would cancel    *
 *      yielding x_hi = x. Since (floating-point) arithmetic is not           *
 *      associative, this has the effect of rounding off the lower bits of x. *
 *                                                                            *
 *      For double-double, we split the higher double in the input. That is,  *
 *      we cast the input to a double and then split this (as a double).      *
 *  Notes:                                                                    *
 *      1.) Floating-point barriers are used to guard against aggressive      *
 *          optimizations. On most architectures, and with most modern        *
 *          compilers, this will produce a no-op meaning there is no harm to  *
 *          performance. On some architectures these barriers will produce a  *
 *          move operation, which minimally impacts performance. On compilers *
 *          that do not support barriers, the volatile keyword is used which  *
 *          greatly impacts performance. GCC, Clang, MSVC, and many other     *
 *          compilers do no need to use the volatile keyword.                 *
 *                                                                            *
 *      2.) For 128-bit double-double the function is of the form             *
 *          (long double, double) -> long double. Otherwise the signature is  *
 *          (long double, long double) -> long double.                        *
 *  References:                                                               *
 *      1.) Hida, Y., Li, X., Bailey, D. (May 2008).                          *
 *          Library for Double-Double and Quad-Double Arithmetic              *
 *                                                                            *
 *      2.) Schewchuk, J. (October 1997).                                     *
 *          Adaptive Precision Floating-Point Arithmetic                      *
 *          and Fast Robust Geometric Predicates.                             *
 *          Discrete & Computational Geometry Vol 18, Number 3: Pages 305-363 *
 ******************************************************************************
 *                                DEPENDENCIES                                *
 ******************************************************************************
 *  1.) tmpl_config.h:                                                        *
 *          Contains the TMPL_ALWAYS_INLINE macro.                            *
 *  2.) tmpl_attributes.h:                                                    *
 *          Provides optional C23 attributes for optimization.                *
 *  3.) tmpl_float_barrier.h:                                                 *
 *          Provides macros to protect against aggressive optimizations.      *
 *  4.) tmpl_split.h:                                                         *
 *          Function prototype / forward declaration provided here.           *
 *  5.) tmpl_cast.h:                                                          *
 *          Provides the TMPL_CAST macro for C vs. C++ compatibility.         *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       August 28, 2024                                               *
 ******************************************************************************
 *                              Revision History                              *
 ******************************************************************************
 *  2026/07/07: Ryan Maguire                                                  *
 *      Merged inline and non-inline versions, added float barrier.           *
 *  2026/12/01: Ryan Maguire                                                  *
 *      Removed TMPL_VOLATILE dependency.                                     *
 ******************************************************************************/

/*  TMPL_ALWAYS_INLINE macro found here.                                      */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Macros preventing aggressive compiler optimizations given here.           */
#include <libtmpl/include/tmpl_float_barrier.h>

/*  Function prototype found here.                                            */
#include <libtmpl/include/tmpl_split.h>

/*  Double-double uses casting for the split.                                 */
#if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_DOUBLEDOUBLE

/*  Helper macros for casting with C vs. C++ compatibility.                   */
#include <libtmpl/include/compat/tmpl_cast.h>

#endif
/*  End of #if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_DOUBLEDOUBLE.                */

/*  Double-double behaves differently than the rest.                          */
#if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_DOUBLEDOUBLE

/*  Function for splitting a long double. The high part is returned.          */
TMPL_FLOATING_POINT_GUARD_BEGIN
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_High_Split(const long double x, const double splitter)
TMPL_UNSEQUENCED
{
    /*  Splitting a double-double is somewhat useless, since a double-double  *
     *  is already "split" as two doubles. It is however useful to split the  *
     *  higher double and cast this back to long double. This is done here.   */
    const double x_double = TMPL_CAST(x, double);

    /*  Split the higher double.                                              */
    const double xhi_double = tmpl_Double_High_Split(x_double, splitter);

    /*  Cast this back to long double (the low part will be zero) and return. */
    return TMPL_CAST(xhi_double, long double);
}
/*  End of tmpl_LDouble_High_Split.                                           */

/*  All other representations follow the usual splitting algorithm.           */
#else

/*  Function for splitting a long double into two parts.                      */
TMPL_FLOATING_POINT_GUARD_BEGIN
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_High_Split(const long double x, const long double splitter)
TMPL_UNSEQUENCED
{
    /*  Variables for the split. We will use floating-point barriers to guard *
     *  them against aggressive optimizations that may ruin the split. On     *
     *  most architectures and with modern compilers these barriers produce a *
     *  no-op and do not harm the performance.                                */
    long double prod, diff, result;

    /*  Scaling the input by the factor rounds off the lower order bits.      */
    prod = x * splitter;

    /*  x * splitter - x may be treated as a single FMA instruction, yielding *
     *  1 round instead of 2. This ruins the split, guard against this.       */
    TMPL_LDOUBLE_BARRIER(prod);

    /*  Remove the lower order bits of the product, which are the higher      *
     *  order bits of the input.                                              */
    diff = prod - x;

    /*  (x * splitter) - ((x * splitter) - x) simplifies to x if the compiler *
     *  aggressively reorders operations. Prevent this with a barrier.        */
    TMPL_LDOUBLE_BARRIER(prod);

    /*  prod now has the higher order bits of x times a scale factor, and     *
     *  diff has only the scale factor. Subtracting recovers the higher order *
     *  bits of the input.                                                    */
    result = prod - diff;

    /*  A final barrier to separate the end of this function from any calling *
     *  functions. This is necessary since this function will likely be       *
     *  inlined when link-time optimization is enabled.                       */
    TMPL_LDOUBLE_BARRIER(result);
    return result;
}
TMPL_FLOATING_POINT_GUARD_END
/*  End of tmpl_LDouble_High_Split.                                           */

#endif
/*  End of #if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_DOUBLEDOUBLE.                */
