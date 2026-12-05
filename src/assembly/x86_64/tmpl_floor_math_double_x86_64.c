/******************************************************************************
 *                                  LICENSE                                   *
 ******************************************************************************
 *  This file is part of libtmpl.                                             *
 *                                                                            *
 *  libtmpl is free software: you can redistribute it and/or modify it        *
 *  under the terms of the GNU General Public License as published by         *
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
 *                              tmpl_floor_double                             *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Contains code for computing the floor function at double precision.   *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_Double_Floor                                                     *
 *  Purpose:                                                                  *
 *      Computes y = floor(x), the largest integer less than or equal to x.   *
 *  Arguments:                                                                *
 *      x (const double):                                                     *
 *          A real number.                                                    *
 *  Output:                                                                   *
 *      floor_x (double):                                                     *
 *          The floor of x at double precision.                               *
 *  Called Instructions:                                                      *
 *      roundsd / vroundsd / vrndscalesd:                                     *
 *          Rounds a double-precision floating-point number in the requested  *
 *          rounding mode. If AVX-512 support is available, then vrndscalesd  *
 *          is used, and if AVX support is available, then vroundsd is used.  *
 *          Otherwise the SSE4.1 instruction roundsd is used. All three of    *
 *          these instructions can be used to compute floor(x).               *
 *  Method:                                                                   *
 *      The roundsd instruction with 9 passed to it computes floor(x). The    *
 *      same is true of the vrndscalesd and vroundsd instructions.            *
 *  Notes:                                                                    *
 *      1.) roundsd, vroundsd, and vrndscalesd correctly handle NaN,          *
 *          infinity, and signed zero.                                        *
 *                                                                            *
 *      2.) roundsd is part of SSE4.1. Use of this file requires a CPU that   *
 *          supports SSE4.1 (introduced in 2007). For older x86_64 CPUs, use  *
 *          the C code instead (set NO_ASM=1 when using the Makefile).        *
 *                                                                            *
 *      3.) vrndscalesd requires AVX-512, and vroundsd requires AVX support.  *
 *          While most modern CPUs support SSE4.1, AVX-512 support is not as  *
 *          universal at the time of this writing. GCC and Clang set the      *
 *          __AVX512F__ and __AVX__ macros to indicate support. This file     *
 *          checks these macros to select the proper instructions.            *
 ******************************************************************************
 *                                DEPENDENCIES                                *
 ******************************************************************************
 *  1.) tmpl_config.h:                                                        *
 *          Provides the TMPL_ALWAYS_INLINE macro.                            *
 *  2.) tmpl_attributes.h:                                                    *
 *          Provides macros for C23 attributes (for optimization).            *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       November 21, 2026                                             *
 ******************************************************************************/

/*  TMPL_ALWAYS_INLINE macro found here.                                      */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Function prototype / forward declaration.                                 */
extern double tmpl_Double_Floor(const double x);

/*  Function for computing the floor of a real number at double precision.    */
TMPL_CONST_FUNC

/*  If SIMD_FAST_MATH mode is enabled, do not use always_inline. This will    *
 *  prevent the compiler from selecting the SIMD versions.                    */
#if TMPL_USE_SIMD_FAST_MATH != 1
TMPL_ALWAYS_INLINE
#endif

double
tmpl_Double_Floor(const double x)
TMPL_UNSEQUENCED
{
    /*  Variable for the output, floor(x).                                    */
    double floor_x;

    /*  SSE4.1 introduced roundsd in 2007 (see below). The newer AVX-512      *
     *  extension introduced vrndscalesd. It uses a similar syntax to roundsd *
     *  but is a bit more general. Using this instruction with rounding mode  *
     *  "9" is equivalent to computing floor(x) without raising inexact.      */
#if defined(__AVX512F__)
    __asm__("vrndscalesd $0x09, %1, %1, %0" : "=x" (floor_x) : "x" (x));

    /*  AVX supports the vroundsd instruction.                                */
#elif defined(__AVX__) || defined(__AVX2__)

    /*  VEX.128 encoded version of the roundsd instruction used below. This   *
     *  is available on CPUs that support AVX, introduced in 2011.            */
    __asm__("vroundsd $0x09, %1, %1, %0" : "=x" (floor_x) : "x" (x));

    /*  Use SSE4.1 instructions as a fallback. SSE4.1 support is very common. */
#else

    /*  roundsd rounds a double-precision floating-point number using the     *
     *  requested rounding mode. Rounding mode "1" is round towards negative  *
     *  infinity, which is equivalent to computing the floor of the input.    *
     *  Rounding mode "9" is the same as rounding mode "1", except the        *
     *  inexact flag is not raised. Use this.                                 */
    __asm__("roundsd $0x09, %0, %0" : "=x" (floor_x) : "0" (x));

#endif
/*  End of #if defined(__AVX512F__).                                          */

    return floor_x;
}
/*  End of tmpl_Double_Floor.                                                 */
