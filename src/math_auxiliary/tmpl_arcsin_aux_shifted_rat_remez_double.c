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
 *                  tmpl_arcsin_aux_shifted_rat_remez_double                  *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes a degree (8, 5) rational Remez approximation for asin(x) and *
 *      acos(x) centered about 5/8 on the interval [1/2, 3/4].                *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_Double_Arcsin_Aux_Shifted_Rat_Remez                              *
 *  Purpose:                                                                  *
 *      Computes a degree (8, 5) rational Remez approximation for a helper    *
 *      function for asin(x) and acos(x) centered about 5/8 on the            *
 *      interval [1/2, 3/4].                                                  *
 *  Arguments:                                                                *
 *      x (const double):                                                     *
 *          A real number in the interval [1/2, 3/4].                         *
 *  Output:                                                                   *
 *      asin_aux_x (double):                                                  *
 *          The shifted auxiliary asin function to double precision.          *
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
 *      use a = 5/4 instead. The coefficients for the degree (7, 5) rational  *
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
 *      1.) Accurate to double precision for 1/2 <= x <= 3/4. There are no    *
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
#define A00 (+1.3344436835559486150217421681023230710485003587460E-01)
#define A01 (+1.5777568671514106162665136442631288211907638315844E-01)
#define A02 (-3.4781590535606918949233992819277539712705765983901E+00)
#define A03 (-9.5116566123320719019812318298068686169154720401092E+00)
#define A04 (-2.6854895449262782039858221662412221647057905557313E+00)
#define A05 (+5.2837338521285221538727308508226414103429810933216E+00)
#define A06 (+2.3915665977684895510963404467916696403756251919663E-01)
#define A07 (-1.8070131098842172889136582604195011563973096833293E-01)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00)
#define B01 (+8.8807335279047759129860969813876165287661332196028E+00)
#define B02 (+2.6202163802735235967050667829354835697378229760076E+01)
#define B03 (+2.6350922521213651997969285148702034061253817541365E+01)
#define B04 (-1.0251275687296684763843468126247268863603176053213E+00)
#define B05 (-8.4576598625269037482384216698222113549881097503589E+00)

/*  Helper macro for evaluating the numerator via Horner's method.            */
#define TMPL_NUM_EVAL(z) \
A00 + z * (\
    A01 + z * (\
        A02 + z * (\
            A03 + z * (\
                A04 + z * (\
                    A05 + z * (\
                        A06 + z * A07\
                    )\
                )\
            )\
        )\
    )\
)

/*  Helper macro for evaluating the denominator via Horner's method.          */
#define TMPL_DEN_EVAL(z) \
B00 + z * (\
    B01 + z * (\
        B02 + z * (\
            B03 + z * (\
                B04 + z * B05\
            )\
        )\
    )\
)

/*  Computes a degree (8, 5) Remez approximation for asin(x) on [1/2, 3/4].   */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
double
tmpl_Double_Arcsin_Aux_Shifted_Rat_Remez(const double x)
TMPL_UNSEQUENCED
{
    /*  The Remez approximation is evaluated on the interval [0, 1/4], the    *
     *  The input lies in the interval [1/2, 3/4], shift by 3/4.              */
    const double x_shift = 0.75 - x;

    /*  The approximation is centered about 5/8, compute the shift.           */
    const double h = x - 0.625;

    /*  Evaluate the rational Remez approximation using Horner's method.      */
    const double num = TMPL_NUM_EVAL(x_shift);
    const double den = TMPL_DEN_EVAL(x_shift);
    const double rat = num / den;
    return h * rat;
}
/*  End of tmpl_Double_Arcsin_Aux_Shifted_Rat_Remez.                          */

/*  Undefine everything to avoid collisions with other macros.                */
#include <libtmpl/include/tmpl_math_undef.h>
