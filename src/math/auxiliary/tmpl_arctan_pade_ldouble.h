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
 *                      tmpl_arctan_pade_ldouble_inline                       *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes the (13, 10) Pade approximant of atan(x).                    *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_LDouble_Arctan_Pade                                              *
 *  Purpose:                                                                  *
 *      Computes the Pade approximant of order (13, 10) for arctan.           *
 *  Arguments:                                                                *
 *      x (long double):                                                      *
 *          A real number.                                                    *
 *  Output:                                                                   *
 *      atan_x (long double):                                                 *
 *          The Pade approximation of atan(x).                                *
 *  Called Functions:                                                         *
 *      None.                                                                 *
 *  Method:                                                                   *
 *      Use Horner's method to evaluate the polynomials for the numerator     *
 *      and denominator.                                                      *
 *                                                                            *
 *          atan(x) - x        a1*x^2 + a2*x^4 + ... + a6*x^12                *
 *          ----------- ~= -------------------------------------------------- *
 *               x             1 + b1*x^2 + b2*x^4 + ... + b5*x^10            *
 *                                                                            *
 *      Label the rational function as rat and return x*(rat + 1).            *
 *                                                                            *
 *      The coefficients are:                                                 *
 *                                                                            *
 *          -------------------------------------------------                 *
 *          |  n  |          an          |        bn        |                 *
 *          -------------------------------------------------                 *
 *          |  0  |          0           |        1         |                 *
 *          |  1  |        -1 / 3        |     65 / 23      |                 *
 *          |  2  |      -256 / 345      |    1430 / 483    |                 *
 *          |  3  |     -818 / 1449      |   4290 / 3059    |                 *
 *          |  4  |    -4624 / 27531     |   2145 / 7429    |                 *
 *          |  5  |  -562621 / 36038079  |    143 / 7429    |                 *
 *          |  6  | -65536 / 1405485081  |        0         |                 *
 *          -------------------------------------------------                 *
 *  Notes:                                                                    *
 *      Accurate to quadruple precision for |x| <= 1/16, where the relative   *
 *      truncation error is less than 3 x 10^-36. The error grows like x^24,  *
 *      so larger arguments need to be reduced before using this function.    *
 *                                                                            *
 *      This function is about 3x faster than calling atan directly. Use if   *
 *      you know your argument is small, or if you don't need many decimals.  *
 ******************************************************************************
 *                                DEPENDENCIES                                *
 ******************************************************************************
 *  1.) tmpl_config.h:                                                        *
 *          Header file containing TMPL_STATIC_INLINE macro.                  *
 *  2.) tmpl_math.h:                                                          *
 *          Header file with the functions prototype.                         *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       September 22, 2022                                            *
 ******************************************************************************/

/*  Include guard to prevent including this file twice.                       */
#ifndef TMPL_ARCTAN_PADE_LDOUBLE_H
#define TMPL_ARCTAN_PADE_LDOUBLE_H

/*  Location of the TMPL_STATIC_INLINE macro.                                 */
#include <libtmpl/include/tmpl_config.h>

/*  Coefficients for the numerator of the Pade approximant of (atan(x) - x)/x.*/
#define A05 (-4.662874112713545053986951569783329489500E-05L)
#define A04 (-1.561184767922840726332832557473443576168E-02L)
#define A03 (-1.679561221895318005157822091460535396462E-01L)
#define A02 (-5.645272601794340924775707384403036576950E-01L)
#define A01 (-7.420289855072463768115942028985507246377E-01L)
#define A00 (-3.333333333333333333333333333333333333333E-01L)

/*  Coefficients for the denominator of the Pade approximant.                 */
#define B05 (1.924888948714497240543814779916543276349E-02L)
#define B04 (2.887333423071745860815722169874814914524E-01L)
#define B03 (1.402419091206276560967636482510624387055E+00L)
#define B02 (2.960662525879917184265010351966873706004E+00L)
#define B01 (2.826086956521739130434782608695652173913E+00L)
#define B00 (1.000000000000000000000000000000000000000E+00L)

/*  Function for computing the (13, 10) Pade approximant of atan(x).          */
TMPL_STATIC_INLINE
long double tmpl_LDouble_Arctan_Pade(long double x)
{
    /*  The numerator is in terms of x^{2n+1} and the denominator is in terms *
     *  of x^{2n}. Compute the square of x and use this.                      */
    const long double x2 = x*x;

    /*  Use Horner's method to evaluate the two polynomials.                  */
    const long double p = x2*(A00+x2*(A01+x2*(A02+x2*(A03+x2*(A04+x2*A05)))));
    const long double q = B00+x2*(B01+x2*(B02+x2*(B03+x2*(B04+x2*B05))));

    /*  p/q is the Pade approximant for (atan(x) - x)/x. Compute atan(x) by   *
     *  adding 1 and multiplying by x.                                        */
    return x*(1.0L + p/q);
}
/*  End of tmpl_LDouble_Arctan_Pade.                                          */

/*  Undefine all macros in case someone wants to #include this file.          */
#include "tmpl_math_undef.h"

#endif
/*  End of include guard.                                                     */
