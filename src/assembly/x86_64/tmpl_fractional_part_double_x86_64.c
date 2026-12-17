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
 *                         tmpl_fractional_part_double                        *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes the fractional part of a double.                             *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_Double_Fractional_Part                                           *
 *  Purpose:                                                                  *
 *      Computes the fractional part of the input.                            *
 *  Arguments:                                                                *
 *      x (const double):                                                     *
 *          A real number.                                                    *
 *  Output:                                                                   *
 *      frac_x (double):                                                      *
 *          The fractional part of x at double precision.                     *
 *  Called Instructions:                                                      *
 *      roundsd / vroundsd / vrndscalesd:                                     *
 *          Rounds a double-precision floating-point number in the requested  *
 *          rounding mode. If AVX-512 support is available, then vrndscalesd  *
 *          is used, and if AVX support is available, then vroundsd is used.  *
 *          Otherwise the SSE4.1 instruction roundsd is used. All three of    *
 *          these instructions can be used to compute floor(x).               *
 *      subsd / vsubsd:                                                       *
 *          Subtracts double-precision numbers.                               *
 *  Method:                                                                   *
 *      Compute x - trunc(x).                                                 *
 *  Notes:                                                                    *
 *      1.) roundsd, vroundsd, and vrndscalesd correctly handle NaN,          *
 *          infinity, and signed zero. vsubsd and subsd do as well.           *
 *                                                                            *
 *      2.) roundsd is part of SSE4.1. Use of this file requires a CPU that   *
 *          supports SSE4.1 (introduced in 2007). For older x86_64 CPUs, use  *
 *          the C code instead (set NO_ASM=ON when using the Makefile).       *
 *                                                                            *
 *      3.) vrndscalesd requires AVX-512, and vroundsd requires AVX support.  *
 *          While most modern CPUs support SSE4.1, AVX-512 support is not as  *
 *          universal at the time of this writing. GCC and Clang set the      *
 *          __AVX512F__ and __AVX__ macros to indicate support. This file     *
 *          checks these macros to select the proper instructions.            *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       December 16, 2026                                             *
 ******************************************************************************/

/*  TMPL_ALWAYS_INLINE macro found here.                                      */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Function prototype / forward declaration.                                 */
extern double tmpl_Double_Fractional_Part(const double x);

/*  Double-precision fractional part function for x86_64 machines.            */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
double
tmpl_Double_Fractional_Part(const double x)
TMPL_UNSEQUENCED
{
    /*  Variable for the output, x - trunc(x).                                */
    double frac_x;

    /*  Scratch variable for trunc(x), computed in an intermediate step.      */
    double trunc_x;

    /*  AVX-512 has the vrndscalesd (round scalar) instruction.               */
#if defined(__AVX512F__)

    /*  AVX-512 contains the vrndscalesd instruction which can be used to     *
     *  truncate the input. Rounding mode "3" rounds the value towards zero.  *
     *  Rounding mode "11" is the same as rounding mode "3", except the       *
     *  inexact flag is not raised. Use this and store the result in trunc_x. */
    __asm__(
        "vrndscalesd $0x0B, %[x], %[x], %[trunc_x]\n\t"

        /*  AVX has the vsubsd instruction, which subtracts double-precision  *
         *  floating-point numbers. Compute x - trunc(x).                     */
        "vsubsd %[trunc_x], %[x], %[frac_x]"

        /*  Output operands:                                                  *
         *      "=v":                                                         *
         *          Any SSE register.                                         *
         *      "=&v":                                                        *
         *          trunc_x is written before x is read for the last time, so *
         *          it must not share a register with x (early clobber).      */
        : [frac_x] "=v" (frac_x),
          [trunc_x] "=&v" (trunc_x)

        /*  Input operand: x may be in any SSE register.                      */
        : [x] "v" (x)
    );

    /*  AVX supports the vroundsd instruction.                                */
#elif defined(__AVX__) || defined(__AVX2__)

    /*  VEX.128 encoded version of the roundsd instruction used below. This   *
     *  is available on CPUs that support AVX, introduced in 2011.            */
    __asm__(
        "vroundsd $0x0B, %[x], %[x], %[trunc_x]\n\t"

        /*  Subtract trunc(x) from x.                                         */
        "vsubsd %[trunc_x], %[x], %[frac_x]"

        /*  Output operands: The same as the AVX-512 version above, but with  *
         *  "x" since VEX encoding can only address xmm0 to xmm15.            */
        : [frac_x] "=x" (frac_x),
          [trunc_x] "=&x" (trunc_x)

        /*  Input operand: x may be in any SSE register.                      */
        : [x] "x" (x)
    );

    /*  Use SSE4.1 instructions as a fallback. SSE4.1 support is very common. */
#else

    /*  Copy x into the two scratch variables. x and trunc_x may or may not   *
     *  share the same register, depending on what the compiler thinks is     *
     *  best. As such, these copies may result in no additional instructions. */
    frac_x = x;
    trunc_x = x;

    /*  roundsd rounds a double-precision floating-point number using the     *
     *  requested rounding mode. Rounding mode "3" is round towards zero,     *
     *  which is equivalent to truncating the input. Rounding mode "11" is    *
     *  the same as rounding mode "3", except that the inexact flag is not    *
     *  raised. Use this.                                                     */
    __asm__(
        "roundsd $0x0B, %[trunc_x], %[trunc_x]\n\t"

        /*  frac_x is still storing x, and trunc_x stores trunc(x). Compute   *
         *  the fractional part by subtracting trunc_x from frac_x.           */
        "subsd %[trunc_x], %[frac_x]"

        /*  Output operands:                                                  *
         *      "+x":                                                         *
         *          Both are read and then written. Two outputs never share   *
         *          a register, so no early clobber is needed.                */
        : [frac_x] "+x" (frac_x),
          [trunc_x] "+x" (trunc_x)
    );

#endif
/*  End of #if defined(__AVX512F__).                                          */

    /*  frac_x now stores x - trunc(x). Return to the caller.                 */
    return frac_x;
}
/*  End of tmpl_Double_Fractional_Part.                                       */
