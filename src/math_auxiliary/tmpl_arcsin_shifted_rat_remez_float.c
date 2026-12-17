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
 *                    tmpl_arcsin_shifted_rat_remez_float                     *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes asin(x) on the interval [1/2, 3/4] to single precision.      *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_Float_Arcsin_Shifted_Rat_Remez                                   *
 *  Purpose:                                                                  *
 *      Computes asin(x) on the interval [1/2, 3/4].                          *
 *  Arguments:                                                                *
 *      x (const float):                                                      *
 *          A real number in the interval [1/2, 3/4].                         *
 *  Output:                                                                   *
 *      asin_x (float):                                                       *
 *          asin(x) to single precision.                                      *
 *  Called Functions:                                                         *
 *      src/math_auxiliary/                                                   *
 *          tmpl_Float_Arcsin_Aux_Shifted_Rat_Remez:                          *
 *              Computes the rational Remez approximation for the shifted     *
 *              auxiliary asin function.                                      *
 *  Method:                                                                   *
 *      A degree (4, 2) rational Remez approximation for the function         *
 *                                                                            *
 *          f(x) = asin(x) - asin(5/8) - 1.25 * (x - 5/8)                     *
 *                                                                            *
 *      is provided by the auxiliary helper function. asin(x) can be computed *
 *      by adding asin(5/8) + 1.25 * (x - 5/8) to the result. To improve      *
 *      accuracy we split asin(5/8) into two parts, high and low, and add.    *
 *  Notes:                                                                    *
 *      1.) Accurate to single precision for 1/2 <= x <= 3/4. There are no    *
 *          checks that the input falls within this interval.                 *
 ******************************************************************************
 *                                DEPENDENCIES                                *
 ******************************************************************************
 *  1.) tmpl_config.h:                                                        *
 *          Header file containing the TMPL_ALWAYS_INLINE macro.              *
 *  2.) tmpl_attributes.h:                                                    *
 *          Header with macros for C23 attributes on supported compilers.     *
 *  3.) tmpl_math_auxiliary.h:                                                *
 *          Contains the function prototype / forward declaration.            *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       December 17, 2026                                             *
 ******************************************************************************/

/*  Location of the TMPL_ALWAYS_INLINE macro.                                 */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Function prototype / forward declaration found here.                      */
#include <libtmpl/include/tmpl_math_auxiliary.h>

/*  Computes asin(x) to single precision on the interval [1/2, 3/4].          */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
float
tmpl_Float_Arcsin_Shifted_Rat_Remez(const float x)
TMPL_UNSEQUENCED
{
    /*  asin(5/8) to extra precision using two floats.                        */
    const float asin_five_eigths_hi = +6.75131559371948242187500000000000E-01F;
    const float asin_five_eigths_lo = -2.64349165949784437347056119857958E-08F;

    /*  The approximation is centered about 5/8, compute the shift.           */
    const float h = x - 0.625F;

    /*  Evaluate the rational Remez approximation.                            */
    const float rat = tmpl_Float_Arcsin_Aux_Shifted_Rat_Remez(x);

    /*  The approximation is for asin(x) - asin(5/8) - 1.25 * (x - 5/8).      *
     *  Compute asin(x) from this.                                            */
    const float low_bits = asin_five_eigths_lo + rat;
    return asin_five_eigths_hi + (1.25F * h + low_bits);
}
/*  End of tmpl_Float_Arcsin_Shifted_Rat_Remez.                               */
