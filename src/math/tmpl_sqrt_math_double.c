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
 *                              tmpl_sqrt_double                              *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes the square root of a number at double precision.             *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_Double_Sqrt                                                      *
 *  Purpose:                                                                  *
 *      Computes y = sqrt(x), the unique non-negative number y such that for  *
 *      non-negative x we have x = y^2.                                       *
 *  Arguments:                                                                *
 *      x (const double):                                                     *
 *          A real number.                                                    *
 *  Output:                                                                   *
 *      sqrt_x (double):                                                      *
 *          The square root of x at double precision.                         *
 *  IEEE-754 Version:                                                         *
 *      Called Functions:                                                     *
 *          src/math_auxiliary/                                               *
 *              tmpl_Double_Sqrt_Remez:                                       *
 *                  Computes sqrt(x) near x = 1 using a Remez polynomial.     *
 *      Method:                                                               *
 *          Use a combination of square root rules, Remez polynomials, and    *
 *          Newton's method. That is, sqrt(x) is computed as follows:         *
 *                                                                            *
 *              If x < 0:                                                     *
 *                  return Not-a-Number.                                      *
 *              If x = +/- NaN, +Inf, or 0:                                   *
 *                  return x.                                                 *
 *              If x is subnormal (denormal):                                 *
 *                  normalize by 2^52 and proceed to the next part.           *
 *                                                                            *
 *          Put x into (binary) scientific form, x = 1.m * 2^b. We then do:   *
 *                                                                            *
 *              sqrt(x) = sqrt(1.m * 2^b)                                     *
 *                      = sqrt(1.m) * sqrt(2^b)                               *
 *                      = sqrt(1.m) * 2^{b/2}                                 *
 *                      = sqrt(u) * 2^{b/2}     with u = 1.m                  *
 *                      = sqrt(ut/t) * 2^{b/2}  with t = 1 + k/128 for some k.*
 *                      = sqrt(u/t) * sqrt(t) * 2^{b/2}                       *
 *                                                                            *
 *          Choose t = 1 + k/128 by choosing k to be the largest integer such *
 *          that 1 + k/128 <= u. Precompute sqrt(t) and 1/t in a table. The   *
 *          value u/t is now between 1 and 1 + 1/128. Compute sqrt(u/t) by:   *
 *                                                                            *
 *              y = sqrt(u/t)                                                 *
 *                = sqrt(1 + s)             with s = u/t - 1.                 *
 *                ~ 1 + s * p(s)                                              *
 *                                                                            *
 *          where p(s) is the degree 1 Remez polynomial for the function      *
 *                                                                            *
 *                     sqrt(s + 1) - 1                                        *
 *              f(s) = ---------------                                        *
 *                            s                                               *
 *                                                                            *
 *          on the interval [0, 1 / 128]. y now approximates sqrt(1.m) to     *
 *          about 9 or 10 decimals. Scaling this by 2^{b/2} gives us an       *
 *          approximation for sqrt(x) to about 9 or 10 decimals. We can       *
 *          double this using Newton's method. We have:                       *
 *                                                                            *
 *                    y ~ sqrt(x)                                             *
 *              y^2 - x ~ 0                                                   *
 *                 f(y) = y^2 - x                                             *
 *                f'(y) = 2y                                                  *
 *                                                                            *
 *          Apply Newton's method for 1 iteration:                            *
 *                                                                            *
 *                  out = y - f(y) / f'(y)                                    *
 *                      = y - (y^2 - x) / (2y)                                *
 *                      = (2y^2 - y^2 + x) / (2y)                             *
 *                      = (y^2 + x) / (2y)                                    *
 *                      = (y + x / y) / 2                                     *
 *                                                                            *
 *          The correct the rounding, we set hi = 2^-16 * floor(2^16 * out)   *
 *          and then create a compensation term for the square root:          *
 *                                                                            *
 *              error = ((x - hi * hi) - (out - hi) * (out + hi)) / (2 * out) *
 *                                                                            *
 *          This error term contains the lower order bits of sqrt(x). Adding  *
 *          this to the output gives us sqrt(x).                              *
 *      Error:                                                                *
 *          Based on 788,968,857 samples with 0 < x < 10^6.                   *
 *              max relative error: 0.0000000000000000E+00                    *
 *              rms relative error: 0.0000000000000000E+00                    *
 *              max absolute error: 0.0000000000000000E+00                    *
 *              rms absolute error: 0.0000000000000000E+00                    *
 *          Values assume hardware FMA is available. Errors were computed     *
 *          by comparing against a hardware sqrt instruction. If FMA is not   *
 *          available, the peak error is bounded by 1 ULP.                    *
 *  Portable Version:                                                         *
 *      Called Functions:                                                     *
 *          src/math_auxiliary/                                               *
 *              tmpl_Double_Sqrt_Pade:                                        *
 *                  Computes sqrt(x) via a Pade approximant.                  *
 *          src/math/                                                         *
 *              tmpl_Double_Is_NaN_Or_Inf:                                    *
 *                  Determines of a double is NaN or infinity.                *
 *              tmpl_Double_Pow2:                                             *
 *                  Computes 2^n as a double for integer n.                   *
 *              tmpl_Double_Base2_Mant_and_Exp:                               *
 *                  Gets an input into scientific form x = m * 2^b.           *
 *      Method:                                                               *
 *          Similar to the IEEE-754 method but without the lookup table. Put  *
 *          x into scientific form x = m * 2^b with 1 <= m < 2. Compute       *
 *          sqrt(m) using a Pade approximant. We double the precision of the  *
 *          Pade approximant by applying one iteration of Halley's method,    *
 *          instead of Newton's method.                                       *
 *  Notes:                                                                    *
 *      1.) libtmpl provides double-precision sqrt using assembly on several  *
 *          architectures. This is significantly faster than the C code       *
 *          provided below. This implementation should only be used on        *
 *          machines that lack a hardware square root. To force the use of    *
 *          this file, set NO_ASM=ON when using the Makefile.                 *
 ******************************************************************************
 *                                DEPENDENCIES                                *
 ******************************************************************************
 *  1.) tmpl_config.h:                                                        *
 *          Header file containing the TMPL_USE_MATH_ALGORITHMS macro.        *
 *  2.) tmpl_ieee754_double.h:                                                *
 *          Header file containing the IEEE data type.                        *
 *  3.) tmpl_attributes.h:                                                    *
 *          Provides optional C23 attributes for optimization.                *
 *  4.) tmpl_math.h:                                                          *
 *          Header file providing the forward declaration.                    *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       February 22, 2022                                             *
 ******************************************************************************/

/*  Location of the TMPL_USE_MATH_ALGORITHMS macro.                           */
#include <libtmpl/include/tmpl_config.h>

/*  Only used if libtmpl algorithms are requested.                            */
#if TMPL_USE_MATH_ALGORITHMS == 1

/*  Location of the TMPL_HAS_IEEE754_DOUBLE macro and IEEE data type.         */
#include <libtmpl/include/types/tmpl_ieee754_double.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Common math constants like sqrt(2) found here.                            */
#include <libtmpl/include/constants/tmpl_math_constants.h>

/*  Auxiliary helper functions found here.                                    */
#include <libtmpl/include/tmpl_math_auxiliary.h>

/*  Function prototype / forward declaration found here.                      */
#include <libtmpl/include/tmpl_math.h>

/*  Check for IEEE-754 support. This is significantly faster.                 */
#if TMPL_HAS_IEEE754_DOUBLE == 1

/******************************************************************************
 *                              IEEE-754 Version                              *
 ******************************************************************************/

/*  Lookup table of pre-computed values for sqrt(x).                          */
#include "auxiliary/tmpl_sqrt_table_double.h"

/*  Function for computing square roots at double precision.                  */
TMPL_CONST_FUNC
double
tmpl_Double_Sqrt(const double x)
TMPL_UNSEQUENCED
{
    /*  Union of a double and the bits representing a double.                 */
    tmpl_IEEE754_Double w;

    /*  Union for the high part of sqrt(x), used to compute the error term.   */
    tmpl_IEEE754_Double hi;

    /*  Error term for sqrt(x), used to achieve correct rounding.             */
    double err;

    /*  Integer for indexing the arrays defined above.                        */
    unsigned int ind;

    /*  The exponent part of the output.                                      */
    unsigned int exponent;

    /*  Variable for storing the exponent mod 2.                              */
    unsigned int parity;

    /*  Set the double part of the union to the input.                        */
    w.r = x;

    /*  Special cases. sqrt(negative) is undefined. sqrt(0) = 0,              *
     *  sqrt(inf) = inf, and sqrt(Not-A-Number) = Not-A-Number.               */
    if (TMPL_DOUBLE_IS_NEGATIVE(w))
    {
        /*  Minus zero (-0) should be treated the same as zero. In this case, *
         *  return sqrt(-0) = -0. To preserve the sign, return the input.     */
        if (x == 0.0)
            return x;

        /*  For all x < 0, return Not-A-Number.                               */
        return TMPL_NAN;
    }

    /*  NaN or positive infinity. Simply return the input.                    */
    if (TMPL_DOUBLE_IS_NAN_OR_INF(w))
        return x;

    /*  Subnormal number or zero.                                             */
    if (TMPL_DOUBLE_EXPO_BITS(w) == 0x00U)
    {
        /*  sqrt(0) = 0.0.                                                    */
        if (w.r == 0.0)
            return x;

        /*  Non-zero subnormal number. Normalize by multiplying by 2^52,      *
         *  which is 4.503599627370496 x 10^15.                               */
        w.r *= TMPL_DOUBLE_NORMALIZE;

        /*  Compute the exponent. Since we normalized by a power of two we    *
         *  need to subtract this from the value. To compute the correctly    *
         *  rounded exponent after division by 2, subtract 1 more before      *
         *  dividing, so subtract by 52 + 1 = 53. Finally, shift by the bias. *
         *  In total, we have:                                                *
         *                                                                    *
         *      exponent = 1023 - ((1023 - expo) + 53) / 2                    *
         *               = 485 + (expo + 1) / 2                               *
         *                                                                    *
         *  Where division, "/", means integer division. Using bit-wise shift *
         *  this is equivalent to:                                            *
         *                                                                    *
         *      exponent = 0x1E5 + ((expo + 1) >> 1)                          *
         *                                                                    *
         *  where 0x1E5 is 485 in hexadecimal. Compute this.                  */
        exponent = 0x1E5U + ((w.bits.expo + 0x01U) >> 1U);
    }

    /*  Normal number. Compute the exponent. This is the exponent of the      *
     *  original number divided by 2 since we are taking the square root. A   *
     *  little care is needed to account for the bias. The exponent is        *
     *                                                                        *
     *      e = E - B                                                         *
     *                                                                        *
     *  where B is the bias and E is the number stored in w.bits.expo. We     *
     *  want to solve for the exponent of the new number. We want:            *
     *                                                                        *
     *      e / 2 = E' - B = (E - B) / 2                                      *
     *                                                                        *
     *  where E' is the resulting number stored in the expo bits of the       *
     *  output. We compute:                                                   *
     *                                                                        *
     *      E' = (E + B) / 2                                                  *
     *                                                                        *
     *  The bias for 64-bit double is 1023, which is not even. However, 1024  *
     *  is, so we write:                                                      *
     *                                                                        *
     *      E' = (E + B) / 2                                                  *
     *         = ((E - 1) + (B + 1)) / 2                                      *
     *         = ((E - 1) + 1024) / 2                                         *
     *         = (E - 1) / 2 + 512                                            *
     *                                                                        *
     *  Note that we've already checked that E != 0, so E - 1 will not        *
     *  wrap around. That is, E - 1 >= 0. The number 512 is 0x200 in hex.     */
    else
        exponent = ((TMPL_DOUBLE_EXPO_BITS(w) - 1U) >> 1U) + 0x200U;

    /*  The parity determines if we scale the final result by sqrt(2) or not. *
     *  This can be determined by the whether or not the exponent is odd.     *
     *  Note that the bias is odd, so exponent - bias changes the parity of   *
     *  the true exponent. That is, if the exponent is 1, which is odd, then  *
     *  the number stored in w.bits.expo is 1024 since 1024 - 1023 = 1. To    *
     *  determine if the exponent is odd, we check if 1 + w.bits.expo is odd. */
    parity = (TMPL_DOUBLE_EXPO_BITS(w) + 1U) & 1U;

    /*  Reset the exponent to the bias. Since x = 1.m * 2^(expo - bias), by   *
     *  setting expo = bias we have x = 1.m, so 1 <= x < 2.                   */
    w.bits.expo = TMPL_DOUBLE_BIAS;

    /*  We compute sqrt(x) via:                                               *
     *                                                                        *
     *      sqrt(x) = sqrt(1.m * 2^b)                                         *
     *              = sqrt(1.m) * sqrt(2^b)                                   *
     *              = sqrt(1.m) * 2^(b/2)                                     *
     *                                                                        *
     *  We then let u = 1.m and write u = u * t / t where t is the greatest   *
     *  value t = 1 + k/128 such that t <= u. Precompute sqrt(t) in a table   *
     *  and then have:                                                        *
     *                                                                        *
     *      sqrt(x) = sqrt(u) * 2^(b/2)                                       *
     *              = sqrt(ut/t) * 2^(b/2)                                    *
     *              = sqrt(u/t) * sqrt(t) * 2^(b/2)                           *
     *                                                                        *
     *  The value u/t is between 1 and 1 + 1/128. We compute sqrt(u/t) via a  *
     *  Remez polynomial in the variable 1 + (u/t - 1).                       *
     *                                                                        *
     *  We compute the value t = 1 + k/128 by computing k. The value k can be *
     *  obtained from the mantissa of the input. We have:                     *
     *                                                                        *
     *           0.5 0.25 0.125 0.0625 0.03125 0.015625 0.0078125             *
     *            |   |    |     |      |       |        |                    *
     *            V   V    V     V      V       V        V                    *
     *      u = 1.a   b    c     d      e       f        g        ....        *
     *                                                                        *
     *  If we treat abcdefg as an integer in binary, this is the number k     *
     *  such that t = 1 + k/128. So we simply need to read off this value     *
     *  from the mantissa. The value 1 / (1 + k/128) is stored in the rcpr    *
     *  array. man0 is 4 bits wide, so we need this and the first 3 bits of   *
     *  man1, the next part of the mantissa.                                  */
    ind = w.bits.man0;

    /*  Obtain the last 3 bits of man1 by shifting down 13 bits. man1 is 16   *
     *  bits wide.                                                            */
    ind = (ind << 3U) + (w.bits.man1 >> 13U);

    /*  Compute s = u/t via s = u * (1/t) using the array rcpr.               */
    w.r *= tmpl_double_rcpr_table[ind];

    /*  Compute the Remez minimax approximation for sqrt. Peak error 10^-9.   */
    w.r = tmpl_Double_Sqrt_Remez(w.r);

    /*  Get the correctly rounded down integer exponent / 2.                  */
    w.bits.expo = exponent & 0x7FFU;

    /*  We wrote u = ut/t = (u/t) * t and have thus far computed sqrt(u/t).   *
     *  Scale the result by sqrt(t), which is given in the lookup table.      */
    w.r *= tmpl_double_sqrt_table[ind];

    /*  If the exponent is odd, expo/2 is not an integer. Writing expo = 2k+1 *
     *  we have expo/2 = k + 1/2, so 2^{expo/2} = 2^{k+1/2} = 2^{k} * 2^{1/2} *
     *  which is equal to sqrt(2) * 2^{k}. We need to multiply the result by  *
     *  sqrt(2) in the case that exponent is odd.                             */
    if (parity)
        w.r *= tmpl_double_sqrt_two;

    /*  The quicker Halley's method used for normal numbers has the fault of  *
     *  causing underflow for very small inputs and overflow for very large   *
     *  ones. We need to be able to compute w^2 as an intermediate step,      *
     *  which may cause problems. Newton's method only requires w in the      *
     *  intermediate steps, but the convergence is slower, quadratic instead  *
     *  of cubic. For very small and very large numbers use Newton's method.  */
    if (TMPL_DOUBLE_EXPO_BITS(w) <= TMPL_DOUBLE_UBIAS - 0x200U ||
        TMPL_DOUBLE_EXPO_BITS(w) >= TMPL_DOUBLE_UBIAS + 0x1FFU)
    {
        /*  Apply 1 iteration of Newton's method to imrpove the accuracy.     */
        w.r = 0.5 * (w.r + x / w.r);

        /*  Produce the correctly rounded result. Zero out the lower order    *
         *  bits of the output and use this as a correction term.             */
        hi = w;
        hi.bits.man3 = 0x00U;
        err = (x - hi.r * hi.r) - (w.r - hi.r) * (w.r + hi.r);

        /*  Add the componensation term and return.                           */
        return  w.r + 0.5 * err / w.r;
    }

    /*  Otherwise apply a single iteration of Halley's method and return.     */
    return w.r + 2.0 * w.r * (x - w.r * w.r) / (3.0 * w.r * w.r + x);
}
/*  End of tmpl_Double_Sqrt.                                                  */

#else
/*  Else for TMPL_HAS_IEEE754_DOUBLE.                                         */

/******************************************************************************
 *                              Portable Version                              *
 ******************************************************************************/

/*  Pade approximant for sqrt(x) for x near 1.                                */
#include "auxiliary/tmpl_sqrt_rat_remez_double.h"

/*  Function for computing square roots at double precision.                  */
TMPL_CONST_FUNC
double
tmpl_Double_Sqrt(const double x)
TMPL_UNSEQUENCED
{
    /*  Declare necessary variables. C89 requires this at the top.            */
    signed int expo, parity;
    double mant, out;

    /*  For negatives the output is complex. Return NaN.                      */
    if (x < 0.0)
        return TMPL_NAN;

    /*  Special case, NaN or inf, simply return the input.                    */
    if (tmpl_Double_Is_NaN_Or_Inf(x) || (x == 0.0))
        return x;

    /*  Get x into scientific form, x = mant * 2^expo.                        */
    tmpl_Double_Base2_Mant_and_Exp(x, &mant, &expo);

    /*  Negative exponent, compute the parity which must be positive.         */
    if (expo < 0)
    {
        parity = expo % 2;

        /*  It's possible for parity to be -1. The correct parity is then 2   *
         *  plus this value.                                                  */
        if (parity < 0)
            parity += 2;

        /*  Get the correctly rounded down value of expo / 2.                 */
        expo = (expo - 1) / 2;
    }

    /*  Exponent positive, parity and division by 2 can be performed normally.*/
    else
    {
        parity = expo % 2;
        expo = expo / 2;
    }

    /*  Since 1 <= mant < 2, the Pade approximant can accurately compute sqrt.*/
    out = tmpl_Double_Sqrt_Rat_Remez(mant);

    /*  Since sqrt(m * 2^b) = sqrt(m) * 2^{b/3}, multiply by 2^{b/3}.         */
    out *= tmpl_Double_Pow2(expo) * tmpl_double_sqrt_data[parity];

    /*  Apply 1 iteration of Halley's method and return.                      */
    return out + 2.0 * out * (x - out * out) / (3.0 * out * out + x);
}
/*  End of tmpl_Double_Sqrt.                                                  */

#endif
/*  End of #if for TMPL_HAS_IEEE754_DOUBLE.                                   */

#endif
/*  End of #if for TMPL_USE_MATH_ALGORITHMS.                                  */
