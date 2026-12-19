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
 *                        tmpl_arccos_tail_end_double                         *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes acos(x) for 1/2 <= |x| < 1 at double precision.              *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_Double_Arccos_Tail_End                                           *
 *  Purpose:                                                                  *
 *      Computes arccos for 1/2 <= |x| < 1.                                   *
 *  Arguments:                                                                *
 *      x (const double):                                                     *
 *          A real number with 1/2 <= |x| < 1.                                *
 *  Output:                                                                   *
 *      acos_x (double):                                                      *
 *          acos(x) to double precision.                                      *
 *  Called Functions:                                                         *
 *      src/math_auxiliary/                                                   *
 *          tmpl_Double_Arcsin_Aux_Rat_Remez:                                 *
 *              Computes a degree (10, 8) rational Remez approximation for    *
 *              (asin(x) - x) / x.                                            *
 *      src/math/                                                             *
 *          tmpl_Double_Sqrt:                                                 *
 *              Computes the square root of a number.                         *
 *  Method:                                                                   *
 *      Use the following trig identity:                                      *
 *                                                                            *
 *          acos(x) = 2 * asin(sqrt((1 - x) / 2))                             *
 *                                                                            *
 *      The auxiliary helper function computes a degree (10, 8) rational      *
 *      Remez approximation for the function                                  *
 *                                                                            *
 *                 asin(x) - x                                                *
 *          f(x) = -----------                                                *
 *                      x                                                     *
 *                                                                            *
 *      For positive x, acos(x) can then be computed using                    *
 *                                                                            *
 *          acos(x) = 2 * (z + z * r(z))                                      *
 *                                                                            *
 *      where z = sqrt((1 - x) / 2) and r is the rational Remez approximation *
 *      for f. For negative x, we use                                         *
 *                                                                            *
 *          acos(x) = pi - 2 * (z + z * r(z))                                 *
 *                                                                            *
 *      where z = sqrt((1 + x) / 2). For improved accuracy, we split pi into  *
 *      two parts pi = pi_hi + pi_lo and compute                              *
 *                                                                            *
 *          acos(x) = pi_hi - 2 * (z + (z * r(z) - pi_lo / 2))                *
 *                                                                            *
 *      This final expression is returned.                                    *
 *  Notes:                                                                    *
 *      1.) Accurate to double precision for 1/2 <= |x| <= 1. There are no    *
 *          checks that the input falls within these intervals.               *
 *  References:                                                               *
 *      1.) Maguire, Ryan (2024)                                              *
 *          tmpld                                                             *
 *          https://github.com/ryanmaguire/libtmpl_data                       *
 *                                                                            *
 *          Python library providing an implementation of the rational        *
 *          Remez exchange algorithm. The coefficients for the                *
 *          approximation used by this function were computed using this.     *
 *                                                                            *
 *      2.) Tasissa, Abiy (2019)                                              *
 *          Function Approximation and the Remez Exchange Algorithm.          *
 *          https://sites.tufts.edu/atasissa/files/2019/09/remez.pdf          *
 *                                                                            *
 *          Survey of the Remez polynomial and Remez exchange algorithm.      *
 *          The implementation in tmpld is based on these notes.              *
 ******************************************************************************
 *                                DEPENDENCIES                                *
 ******************************************************************************
 *  1.) tmpl_config.h:                                                        *
 *          Header file containing the TMPL_ALWAYS_INLINE macro.              *
 *  2.) tmpl_attributes.h:                                                    *
 *          Header with macros for C23 attributes on supported compilers.     *
 *  3.) tmpl_math_constants.h:                                                *
 *          Provides common math constants like pi and e.                     *
 *  4.) tmpl_math.h:                                                          *
 *          Square root function declared here.                               *
 *  5.) tmpl_math_auxiliary.h:                                                *
 *          Function prototype / forward declaration found here.              *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       January 2, 2023                                               *
 ******************************************************************************
 *                              Revision History                              *
 ******************************************************************************
 *  2023/04/18: Ryan Maguire                                                  *
 *      Changed src/math/tmpl_arccos_tail_end_double.c to include this file.  *
 *  2024/11/08: Ryan Maguire                                                  *
 *      Updating coefficients to use the (8, 8) approximant.                  *
 *  2025/02/13: Ryan Maguire                                                  *
 *      Added references and a more detailed description of the algorithm.    *
 *  2026/10/17: Ryan Maguire                                                  *
 *      Rewrote to use the new auxiliary function. Moved to math_auxiliary    *
 *      directory and replaced TMPL_STATIC_INLINE with TMPL_ALWAYS_INLINE.    *
 ******************************************************************************/

/*  Location of the TMPL_ALWAYS_INLINE macro.                                 */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Common math constants like pi / 2 found here.                             */
#include <libtmpl/include/constants/tmpl_math_constants.h>

/*  Splitting functions used for double-double arithmetic found here.         */
#include <libtmpl/include/tmpl_split.h>

/*  The square root function is provided here.                                */
#include <libtmpl/include/tmpl_math.h>

/*  Function prototype / forward declaration found here.                      */
#include <libtmpl/include/tmpl_math_auxiliary.h>

/*  Function for computing acos(x) for 1/2 <= |x| < 1.                        */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
double
tmpl_Double_Arccos_Tail_End(const double x)
TMPL_UNSEQUENCED
{
    /*  For negative x, use acos(x) = pi - acos(-x).                          */
    if (x < 0.0)
    {
        if (x > -0.75)
        {
            const double hi = +2.245927859731928322162E+00;
            const double lo = -5.572189747846885485498E-17;
            const double r = tmpl_Double_Arcsin_Aux_Shifted_Rat_Remez(-x);
            const double h = -(x + 0.625);
            return hi + (1.25 * h + (lo + r));
        }

        /*  For negative x we have (1 - |x|) / 2 = (1 + x) / 2. We then use   *
         *  acos(x) = pi - 2 * asin(z) where z = sqrt((1 + x) / 2). The       *
         *  auxiliary helper function first computes (asin(z) - z) / z. Note, *
         *  this function takes in the square of z, not z.                    */
        else
        {
            const double z_sq = 0.5 * (1.0 + x);
            const double z = tmpl_Double_Sqrt(z_sq);
            const double rat = tmpl_Double_Arcsin_Aux_Tail_Rat_Remez(z_sq);

            /*  Subtract off the lower bits of pi / 2 to increase accuracy.   */
            const double low_bits = z * rat - tmpl_double_pi_by_two_lo;

            /*  Finish using the formula, acos(x) = pi - 2 * asin(z).         */
            return tmpl_double_pi_hi - 2.0 * (z + low_bits);
        }
    }

    /*  For positive x, use acos(x) = 2 * asin(sqrt((1 - x) / 2)).            */
    else
    {
        if (x < 0.75)
        {
            const double hi = +8.956647938578650158803E-01;
            const double lo = -4.385802753182713867535E-17;
            const double r = tmpl_Double_Arcsin_Aux_Shifted_Rat_Remez(x);
            const double h = x - 0.625;
            return hi - (1.25 * h + (r - lo));
        }

        /*  Compute (asin(z) - z) / z using a Remez approximation.            */
        else
        {
            const double z_sq = 0.5 * (1.0 - x);
            const double z = tmpl_Double_Sqrt(z_sq);
            const double r = tmpl_Double_Arcsin_Aux_Tail_Rat_Remez(z_sq);

            const double z_hi = tmpl_Double_Even_High_Split(z);
            const double z_sq_lo = z_sq - z_hi * z_hi;
            const double err = z_sq_lo - (z - z_hi) * (z + z_hi);

            const double low_bits = z * r + 1.6 * err;;
            return 2.0 * (z + low_bits);
        }
    }
}
/*  End of tmpl_Double_Arccos_Tail_End.                                       */
