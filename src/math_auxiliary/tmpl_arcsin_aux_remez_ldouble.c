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
 *                        tmpl_arcsin_aux_remez_ldouble                       *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes a Remez polynomial for (asin(x) - x) / x at long double      *
 *      precision.                                                            *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_LDouble_Arcsin_Aux_Remez                                         *
 *  Purpose:                                                                  *
 *      Computes a Remez polynomial for (asin(x) - x) / x with |x| < 1/8.     *
 *  Arguments:                                                                *
 *      x (const long double):                                                *
 *          A real number in the interval [-1/8, 1/8].                        *
 *  Output:                                                                   *
 *      asin_aux_x (long double):                                             *
 *          (asin(x) - x) / x to long double precision.                       *
 *  Called Functions:                                                         *
 *      None.                                                                 *
 *  Method:                                                                   *
 *      The function                                                          *
 *                                                                            *
 *                 asin(x) - x                                                *
 *          f(x) = -----------                                                *
 *                       3                                                    *
 *                      x                                                     *
 *                                                                            *
 *      is even, so the degree 2N Remez polynomial for f(x) on [-1/8, 1/8]    *
 *      only requires N + 1 non-zero terms. The value for N depends on how    *
 *      long double is represented:                                           *
 *                                                                            *
 *          long double           |  N                                        *
 *          --------------------------                                        *
 *          64-bit double         |  5                                        *
 *          80-bit extended       |  6                                        *
 *          128-bit double-double | 11                                        *
 *          128-bit quadruple     | 12                                        *
 *                                                                            *
 *      The polynomial is evaluated using Horner's method and then x^2 * p(x) *
 *      is returned, where p is the Remez polynomial.                         *
 *  Notes:                                                                    *
 *      1.) Accurate to long double precision for |x| < 1/8. There are no     *
 *          checks that the input falls within this interval.                 *
 *  References:                                                               *
 *      1.) Maguire, Ryan (2024)                                              *
 *          tmpld                                                             *
 *          https://github.com/ryanmaguire/libtmpl_data                       *
 *                                                                            *
 *          Python library providing an implementation of the Remez exchange  *
 *          algorithm. The coefficients for the approximation used by this    *
 *          function were computed using this.                                *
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

/*  64-bit long double does not need any more precision than 64-bit double.   */
#if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_64_BIT

/******************************************************************************
 *                           64-Bit Double Version                            *
 ******************************************************************************/

/*  Coefficients for the Remez polynomial.                                    */
#define A00 (+1.6666666666666656282068223123425976608084944749225E-01L)
#define A01 (+7.5000000000477487709221965948942091208108455470926E-02L)
#define A02 (+4.4642856787169510460349959042380362966218404462023E-02L)
#define A03 (+3.0382041280922592467016359616068070820054757887653E-02L)
#define A04 (+2.2360260448089283043166165065617887273105315507436E-02L)
#define A05 (+1.8023924505400425891858133408817477737854307884627E-02L)

/*  Helper macro for evaluating a polynomial via Horner's method.             */
#define TMPL_POLY_EVAL(z) \
A00 + z * (A01 + z * (A02 + z * (A03 + z * (A04 + z * A05))))

/*  128-bit double-double, about twice as many terms.                         */
#elif TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_DOUBLEDOUBLE

/******************************************************************************
 *                       128-Bit Double-Double Version                        *
 ******************************************************************************/

/*  Coefficients for the Remez polynomial.                                    */
#define A00 (+1.6666666666666666666666666666650784872607589695692E-01L)
#define A01 (+7.5000000000000000000000002923897431635092511077090E-02L)
#define A02 (+4.4642857142857142857133947990963816347034987956215E-02L)
#define A03 (+3.0381944444444444455074353216622461526989555728769E-02L)
#define A04 (+2.2372159090909084358175880886097621159927350950214E-02L)
#define A05 (+1.7352764423079304304203764715896256147167731021962E-02L)
#define A06 (+1.3964843749451523837478495341903081420831470096296E-02L)
#define A07 (+1.1551800979251447361353303440901941776099934601124E-02L)
#define A08 (+9.7616011356228099999049162397420564093155744865917E-03L)
#define A09 (+8.3908948104459907540826119688556356664437763314650E-03L)
#define A10 (+7.2889913435962068226164320704914292244274297847488E-03L)
#define A11 (+7.0119191979858671361751470903101178723866527439706E-03L)

/*  Helper macro for evaluating a polynomial via Horner's method.             */
#define TMPL_POLY_EVAL(z) \
A00 + z * (\
    A01 + z * (\
        A02 + z * (\
            A03 + z * (\
                A04 + z * (\
                    A05 + z * (\
                        A06 + z * (\
                            A07 + z * (\
                                A08 + z * (\
                                    A09 + z * (\
                                        A10 + z * A11\
                                    )\
                                )\
                            )\
                        )\
                    )\
                )\
            )\
        )\
    )\
)

/*  128-bit quadruple, one more term than double-double.                      */
#elif TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_128_BIT

/******************************************************************************
 *                         128-Bit Quadruple Version                          *
 ******************************************************************************/

/*  Coefficients for the Remez polynomial.                                    */
#define A00 (+1.6666666666666666666666666666666722798227471723186E-01L)
#define A01 (+7.4999999999999999999999999987870866202541207550452E-02L)
#define A02 (+4.4642857142857142857142900565400392261346886875140E-02L)
#define A03 (+3.0381944444444444444383377052934691467652643141594E-02L)
#define A04 (+2.2372159090909090953700302933644012782244640548659E-02L)
#define A05 (+1.7352764423076903690948359992087537440618036068010E-02L)
#define A06 (+1.3964843750005404797903488209286536633393665243779E-02L)
#define A07 (+1.1551800895130688362482604416439293616787975829080E-02L)
#define A08 (+9.7616096580052786843815493708745271393186586661208E-03L)
#define A09 (+8.3903245352397735494128621896211632495992628810721E-03L)
#define A10 (+7.3131907348450885192401814519788433722997125375714E-03L)
#define A11 (+6.4220100543245645857931725782858206532485779276124E-03L)
#define A12 (+6.2914384090993350355710085731397448823721109638209E-03L)

/*  Helper macro for evaluating a polynomial via Horner's method.             */
#define TMPL_POLY_EVAL(z) \
A00 + z * (\
    A01 + z * (\
        A02 + z * (\
            A03 + z * (\
                A04 + z * (\
                    A05 + z * (\
                        A06 + z * (\
                            A07 + z * (\
                                A08 + z * (\
                                    A09 + z * (\
                                        A10 + z * (\
                                            A11 + z * A12\
                                        )\
                                    )\
                                )\
                            )\
                        )\
                    )\
                )\
            )\
        )\
    )\
)

/*  Lastly, extended precision and portable versions.                         */
#else

/******************************************************************************
 *                         80-Bit Extended / Portable                         *
 ******************************************************************************/

/*  Coefficients for the Remez polynomial.                                    */
#define A00 (+1.6666666666666666700478839431174020994603184863746E-01L)
#define A01 (+7.4999999999997883315052985131148192834750298616358E-02L)
#define A02 (+4.4642857145020269890819462744357858260474570452993E-02L)
#define A03 (+3.0381943615799565073569971682988321865420694727732E-02L)
#define A04 (+2.2372310123431793419400941559103256405732714519872E-02L)
#define A05 (+1.7338659029413875730786663849076947396066275319245E-02L)
#define A06 (+1.4615031610277735759811415870282547699196533219510E-02L)

/*  Helper macro for evaluating a polynomial via Horner's method.             */
#define TMPL_POLY_EVAL(z) \
A00 + z * (A01 + z * (A02 + z * (A03 + z * (A04 + z * (A05 + z * A06)))))

#endif
/*  End of 80-bit extended / portable version.                                */

/*  Computes a Remez polynomial for (asin(x) - x) / x.                        */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_Arcsin_Aux_Remez(const long double x)
TMPL_UNSEQUENCED
{
    /*  The Remez polynomial for (asin(x) - x) / x^3 is even. Compute x^2.    */
    const long double x2 = x * x;

    /*  Evaluate the Remez polynomial using Horner's method.                  */
    const long double poly = TMPL_POLY_EVAL(x2);

    /*  (asin(x) - x) / x is given by scaling the polynomial by x^2.          */
    return x2 * poly;
}
/*  End of tmpl_LDouble_Arcsin_Aux_Remez.                                     */

/*  Undefine everything to avoid collisions with other macros.                */
#include <libtmpl/include/tmpl_math_undef.h>
