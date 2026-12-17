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
 *                  tmpl_arcsin_aux_shifted_rat_remez_float                   *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes a degree (4, 2) rational Remez approximation for asin(x) and *
 *      acos(x) centered about 5/8 on the interval [1/2, 3/4].                *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_Float_Arcsin_Aux_Shifted_Rat_Remez                               *
 *  Purpose:                                                                  *
 *      Computes a degree (4, 2) rational Remez approximation for a helper    *
 *      function for asin(x) and acos(x) centered about 5/8 on the            *
 *      interval [1/2, 3/4].                                                  *
 *  Arguments:                                                                *
 *      x (const float):                                                      *
 *          A real number in the interval [1/2, 3/4].                         *
 *  Output:                                                                   *
 *      asin_aux_x (float):                                                   *
 *          The shifted auxiliary asin function to single precision.          *
 *  Called Functions:                                                         *
 *      None.                                                                 *
 *  Method:                                                                   *
 *      The function                                                          *
 *                                                                            *
 *                 asin(x) - asin(5/8) - a * (x - 5 / 8)                      *
 *          f(x) = -------------------------------------                      *
 *                               x - 5 / 8                                    *
 *                                                                            *
 *      can be used to compute asin(x) simply by solving. The logical choice  *
 *      for a is the derivative of asin(x) evaluated at 5/8, which would give *
 *      us a = 8 / sqrt(39). To reduce the error incurred from rounding we    *
 *      use a = 5/4 instead. The coefficients for the degree (3, 2) rational  *
 *      Remez approximation of f have been pre-computed in terms of 3/4 - x   *
 *      on the interval [0, 1/2]. The expression                              *
 *                                                                            *
 *                           p(3/4 - x)                                       *
 *          g(x) = (x - 5/8) ----------                                       *
 *                           q(3/4 - x)                                       *
 *                                                                            *
 *      is evaluated and returned. This can be used to compute both asin(x)   *
 *      and acos(x).                                                          *
 *  Notes:                                                                    *
 *      1.) Accurate to single precision for 1/2 <= x <= 3/4. There are no    *
 *          checks that the input falls within this interval.                 *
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
 *  3.) tmpl_math_auxiliary.h:                                                *
 *          Contains the function prototype / forward declaration.            *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       October 6, 2026                                               *
 ******************************************************************************/

/*  Location of the TMPL_ALWAYS_INLINE macro.                                 */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Function prototype / forward declaration found here.                      */
#include <libtmpl/include/tmpl_math_auxiliary.h>

/*  Coefficients for the numerator of the rational Remez approximation.       */
#define A00 (+1.3344431927229744587895256546730792872511130533313E-01F)
#define A01 (-5.4358975246140157683382643531719386401161108389722E-01F)
#define A02 (-1.2783613352386063310045705357268301835022459481441E+00F)
#define A03 (+3.2955076505840611002501447068510919592770536575341E-01F)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00F)
#define B01 (+3.6247292162813994433472364511190227349887327299325E+00F)
#define B02 (+2.2326497402987127658005711851490104267355353849025E+00F)

/*  Helper macro for evaluating the numerator via Horner's method.            */
#define TMPL_NUM_EVAL(z) A00 + z * (A01 + z * (A02 + z * A03))

/*  Helper macro for evaluating the denominator via Horner's method.          */
#define TMPL_DEN_EVAL(z) B00 + z * (B01 + z * B02)

/*  Computes a degree (4, 2) Remez approximation for asin(x) on [1/2, 3/4].   */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
float
tmpl_Float_Arcsin_Aux_Shifted_Rat_Remez(const float x)
TMPL_UNSEQUENCED
{
    /*  The Remez approximation is evaluated on the interval [0, 1/4], the    *
     *  The input lies in the interval [1/2, 3/4], shift by 3/4.              */
    const float x_shift = 0.75F - x;

    /*  The approximation is centered about 5/8, compute the shift.           */
    const float h = x - 0.625F;

    /*  Evaluate the rational Remez approximation using Horner's method.      */
    const float num = TMPL_NUM_EVAL(x_shift);
    const float den = TMPL_DEN_EVAL(x_shift);
    const float rat = num / den;
    return h * rat;
}
/*  End of tmpl_Float_Arcsin_Aux_Shifted_Rat_Remez.                           */

/*  Undefine everything to avoid collisions with other macros.                */
#include <libtmpl/include/tmpl_math_undef.h>
