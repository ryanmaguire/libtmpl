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
 *                        tmpl_arccos_tail_end_ldouble                        *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes acos(x) for 1/2 <= |x| < 1 at long double precision.         *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_LDouble_Arccos_Tail_End                                          *
 *  Purpose:                                                                  *
 *      Computes arccos for 1/2 <= |x| < 1.                                   *
 *  Arguments:                                                                *
 *      x (const long double):                                                *
 *          A real number with 1/2 <= |x| < 1.                                *
 *  Output:                                                                   *
 *      acos_x (long double):                                                 *
 *          acos(x) to long double precision.                                 *
 *  Called Functions:                                                         *
 *      src/math_auxiliary/                                                   *
 *          tmpl_LDouble_Arcsin_Aux_Rat_Remez:                                *
 *              Computes a rational Remez approximation for (asin(x) - x) / x.*
 *      src/math/                                                             *
 *          tmpl_LDouble_Sqrt:                                                *
 *              Computes the square root of a number.                         *
 *  Method:                                                                   *
 *      Use the following trig identity:                                      *
 *                                                                            *
 *          acos(x) = 2 * asin(sqrt((1 - x) / 2))                             *
 *                                                                            *
 *      The auxiliary helper function computes a rational Remez approximation *
 *      for the function                                                      *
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
 *      1.) Accurate to long double precision for 1/2 <= |x| <= 1. There are  *
 *          no checks that the input falls within these intervals.            *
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
 *      Changed src/math/tmpl_arccos_tail_end_ldouble.c to include this file. *
 *  2024/11/08: Ryan Maguire                                                  *
 *      Changed coefficients to match those found in arccos_rat_remez_ldouble.*
 *      This includes adding (18, 16) approximations for double-double, and   *
 *      making the coefficients for each precision match the output of the    *
 *      Python scripts found in libtmpl_data. This is to help create          *
 *      reproducible results in libtmpl.                                      *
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

#if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_64_BIT


#else

#if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_DOUBLEDOUBLE

#define PI_M_ACOS_11_16_HI (+2.3288370922211325796882940026208886149966740E+00L)
#define PI_M_ACOS_11_16_HI (-4.2561415080893154825086107563676243666154138E-33L)
#define ACOS_11_16_HI (+8.127555613686606587743493806586172639703051294211E-01L)
#define ACOS_11_16_LO (+1.261371698370975932329585700959932183021700038107E-33L)

#define PI_M_ACOS_9_16_HI (+2.16820274344024683353513205792398357893143232E+00L)
#define PI_M_ACOS_9_16_LO (+1.65071442231374897408028802623977511221457439E-32L)
#define ACOS_9_16_HI (+9.7338991014954640492751132535549764813225863931216E-01L)
#define ACOS_9_16_LO (+5.1499892553007896210180946821945566942605423164376E-33L)

#elif TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_128_BIT

#define PI_M_ACOS_11_16_HI (+2.3288370922211325796882940026208843779507963E+00L)
#define PI_M_ACOS_11_16_LO (-1.9095630437396612508610756367624366615413819E-35L)
#define ACOS_11_16_HI (+8.127555613686606587743493806586185158247689811244E-01L)
#define ACOS_11_16_LO (+9.517234519272627329585700959932183021700040522876E-36L)

#define PI_M_ACOS_9_16_HI (+2.16820274344024683353513205792400014192895405E+00L)
#define PI_M_ACOS_9_16_LO (-5.58532985907266791971197376022488778542561121E-35L)
#define ACOS_9_16_HI (+9.7338991014954640492751132535550275184661126548717E-01L)
#define ACOS_9_16_LO (+4.6274902674614615018094682194556694260542321800663E-35L)
#else

#define PI_M_ACOS_11_16_HI (+2.3288370922211325795853770204146826472424436E+00L)
#define PI_M_ACOS_11_16_LO (+1.0291698220620171161272226291830749138924363E-19L)
#define ACOS_11_16_HI (+8.127555613686606587648016131186778920891811139882E-01L)
#define ACOS_11_16_LO (+9.547767539940633252822386408877329585700959932183E-21L)

#define PI_M_ACOS_9_16_HI (+2.16820274344024683361130401149097224333672784E+00L)
#define PI_M_ACOS_9_16_LO (-7.61719535669721572610723834152391971197376022E-20L)
#define ACOS_9_16_HI (+9.7338991014954640490150494791521396109601482748985E-01L)
#define ACOS_9_16_LO (+2.6006377440288837025499112611932018094682194556694E-20L)

#endif


/*  Function for computing acos(x) for 1/2 <= |x| < 1.                        */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_Arccos_Tail_End(const long double x)
TMPL_UNSEQUENCED
{
    /*  For negative x, use acos(x) = pi - acos(-x).                          */
    if (x < 0.0L)
    {
        if (x > -0.75L)
        {
            const long double r = tmpl_LDouble_Arcsin_Aux_Shifted_Rat_Remez(-x);

            if (x > -0.625L)
            {
                const long double h = -(x + 0.5625L);
                const long double low_bits = ACOS_11_16_LO + r;
                return PI_M_ACOS_9_16_HI + (1.25L * h + low_bits);
            }
            else
            {
                const long double h = -(x + 0.6875L);
                const long double low_bits = PI_M_ACOS_11_16_LO + r;
                return PI_M_ACOS_11_16_HI + (1.375L * h + low_bits);
            }
        }

        /*  For negative x we have (1 - |x|) / 2 = (1 + x) / 2. We then use   *
         *  acos(x) = pi - 2 * asin(z) where z = sqrt((1 + x) / 2). The       *
         *  auxiliary helper function first computes (asin(z) - z) / z. Note, *
         *  this function takes in the square of z, not z.                    */
        else
        {
            const long double z_sq = 0.5L * (1.0L + x);
            const long double z = tmpl_LDouble_Sqrt(z_sq);
            const long double rat = tmpl_LDouble_Arcsin_Aux_Rat_Remez(z_sq);

            /*  Subtract off the lower bits of pi / 2 to increase accuracy.   */
            const long double low_bits = z * rat - tmpl_ldouble_pi_by_two_lo;

            /*  Finish using the formula acos(x) = pi - 2 * asin(z).          */
            return tmpl_ldouble_pi_hi - 2.0L * (z + low_bits);
        }
    }

    /*  For positive x, use acos(x) = 2 * asin(sqrt((1 - x) / 2)).            */
    else
    {
        if (x < 0.75L)
        {
            const long double r = tmpl_LDouble_Arcsin_Aux_Shifted_Rat_Remez(x);

            /*  Left half, 1/2 <= x < 5/8, centered at 9/16.                  */
            if (x < 0.625L)
            {
                const long double h = x - 0.5625L;
                const long double low_bits = r - ACOS_9_16_LO;
                return ACOS_9_16_HI - (1.25L * h + low_bits);
            }

            /*  Right half, 5/8 <= x <= 3/4, centered at 11/16.               */
            else
            {
                const long double h = x - 0.6875L;
                const long double low_bits = r - ACOS_11_16_LO;
                return ACOS_11_16_HI - (1.375L * h + low_bits);
            }
        }

        /*  Compute (asin(z) - z) / z using a Remez approximation.            */
        else
        {
            const long double z_sq = 0.5L * (1.0L - x);
            const long double z = tmpl_LDouble_Sqrt(z_sq);
            const long double r = tmpl_LDouble_Arcsin_Aux_Tail_Rat_Remez(z_sq);

            const long double z_hi = tmpl_LDouble_Even_High_Split(z);
            const long double z_sq_lo = z_sq - z_hi * z_hi;
            const long double err = z_sq_lo - (z - z_hi) * (z + z_hi);

            const long double low_bits = z * r + 1.6L * err;;
            return 2.0L * (z + low_bits);
        }
    }
}
/*  End of tmpl_LDouble_Arccos_Tail_End.                                      */

#endif
