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
 *                      tmpl_arcsin_aux_rat_remez_ldouble                     *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes a rational Remez approximation for (asin(x) - x) / x at long *
 *      double precision.                                                     *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_LDouble_Arcsin_Aux_Rat_Remez                                     *
 *  Purpose:                                                                  *
 *      Computes a rational Remez approximation for (asin(x) - x) / x at long *
 *      double precision with |x| < 1/2.                                      *
 *  Arguments:                                                                *
 *      x_sq (const long double):                                             *
 *          The square of a real number in the interval [-1/2, 1/2].          *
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
 *      is even, so the degree (2M, 2N) rational Remez approximation for f(x) *
 *      on [-1/2, 1/2] only requires M + 1 non-zero terms in the numerator    *
 *      and N + 1 terms in the denominator. The values for 2M and 2N depend   *
 *      on how long double is represented:                                    *
 *                                                                            *
 *          long double           | 2M | 2N                                   *
 *          --------------------------------                                  *
 *          64-bit double         |  8 |  8                                   *
 *          80-bit extended       | 10 | 10                                   *
 *          128-bit double-double | 18 | 16                                   *
 *          128-bit quadruple     | 18 | 18                                   *
 *                                                                            *
 *      The polynomials are evaluated using Horner's method and then          *
 *      x^2 * r(x) is returned, where r is the rational Remez approximation.  *
 *  Notes:                                                                    *
 *      1.) Accurate to long double precision for |x| < 1/2. There are no     *
 *          checks that the input falls within this interval.                 *
 *                                                                            *
 *      2.) This function takes in the square of x, not x. This is to avoid   *
 *          precision loss when used in the tail-end acos and asin functions  *
 *          since these use z = sqrt((1 - |x|) / 2). It is more accurate      *
 *          (and less redundant) to evaluate using (1 - |x|) / 2 directly,    *
 *          rather than accepting z as an input and then using z * z for the  *
 *          rational Remez approximation. Because of floating-point round-off *
 *          it is possible that z * z and (1 - |x|) / 2 are not identical.    *
 *          Accepting the square of the input as the argument avoids this.    *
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

/*  64-bit long double does not need any more precision than 64-bit double.   */
#if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_64_BIT

/******************************************************************************
 *                           64-Bit Double Version                            *
 ******************************************************************************/

/*  Coefficients for the numerator of the rational Remez approximation.       */
#define A00 (+1.6666666666666675172610410873893670397705332534766E-01L)
#define A01 (-2.9647442738226227662227816730531167905487357405487E-01L)
#define A02 (+1.6001969221885422620002728104047488222948461774979E-01L)
#define A03 (-2.5510481570923299753106597521125734258850464182357E-02L)
#define A04 (+2.6066097969425698084161039299289750580654299283526E-04L)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (-2.2288465642932880265001552786844795011801858503077E+00L)
#define B02 (+1.6952419643613765253536427641451185252355861194356E+00L)
#define B03 (-5.0120096652401324634399042118435104190674921942622E-01L)
#define B04 (+4.5088915315179338206789332144041574455508322336316E-02L)

/*  Helper macro for evaluating the numerator of the minimax approximation.   */
#define TMPL_NUM_EVAL(z) A00 + z * (A01 + z * (A02 + z * (A03 + z * A04)))

/*  Helper macro for evaluating the denominator of the minimax approximation. */
#define TMPL_DEN_EVAL(z) B00 + z * (B01 + z * (B02 + z * (B03 + z * B04)))

/*  128-bit double-double, a few more terms.                                  */
#elif TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_DOUBLEDOUBLE

/******************************************************************************
 *                       128-Bit Double-Double Version                        *
 ******************************************************************************/

/*  Coefficients for the numerator of the rational Remez approximation.       */
#define A00 (+1.6666666666666666666666666666664788350189637562254E-01L)
#define A01 (-6.7953487712354242990099291900238120450622896941986E-01L)
#define A02 (+1.1355619701189054928815259350893678367527885464757E+00L)
#define A03 (-9.9979136861083282928006642561359481591362191893839E-01L)
#define A04 (+4.9542222658095700720997047654957492978858040391676E-01L)
#define A05 (-1.3619497632743140572113939197481412148395434953723E-01L)
#define A06 (+1.8893779497402919631324865959880798696574760277994E-02L)
#define A07 (-1.0127751917602954409433172851520388851148284103078E-03L)
#define A08 (+4.1609143700050916918858319498134242714677615891134E-06L)
#define A09 (+6.4696737362949374534156401685227073386351317241491E-08L)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (-4.5272092627412545794059575142675126612559407846436E+00L)
#define B02 (+8.5827588460898546608789794442685944915459047796475E+00L)
#define B03 (-8.8306360208378336202588815817320485659747424937872E+00L)
#define B04 (+5.3384058738256903754630967656347814263919363004804E+00L)
#define B05 (-1.9150848930401083056273318508255484392100308165531E+00L)
#define B06 (+3.9045152646310497764421888758341621567344879035072E-01L)
#define B07 (-4.0182950418681216866081620646525767180994128570348E-02L)
#define B08 (+1.5253118366959016080034727353403314522149230079670E-03L)

/*  Helper macro for evaluating the numerator of the minimax approximation.   */
#define TMPL_NUM_EVAL(z) \
A00 + z * (\
    A01 + z * (\
        A02 + z * (\
            A03 + z * (\
                A04 + z * (\
                    A05 + z * (\
                        A06 + z * (\
                            A07 + z * (\
                                A08 + z * A09\
                            )\
                        )\
                    )\
                )\
            )\
        )\
    )\
)

/*  Helper macro for evaluating the denominator of the minimax approximation. */
#define TMPL_DEN_EVAL(z) \
B00 + z * (\
    B01 + z * (\
        B02 + z * (\
            B03 + z * (\
                B04 + z * (\
                    B05 + z * (\
                        B06 + z * (\
                            B07 + z * B08\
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

/*  Coefficients for the numerator of the rational Remez approximation.       */
#define A00 (+1.6666666666666666666666666666666666073877596756070E-01L)
#define A01 (-7.6700614734619118365434524638304687358182040821545E-01L)
#define A02 (+1.4821270734560540775666984835883256731244224983422E+00L)
#define A03 (-1.5598224633361405833033972592249278344651935085291E+00L)
#define A04 (+9.6920164208481687154222268321287666268727342576729E-01L)
#define A05 (-3.5986680721775273406514116089616386618184622270135E-01L)
#define A06 (+7.6785772763468498604602639826159156388835866429342E-02L)
#define A07 (-8.4430406144437347532679702179491678690070473432224E-03L)
#define A08 (+3.6223164378373865123074792159695731788280257752617E-04L)
#define A09 (-1.1213256676804544045464033552965475861803573419292E-06L)
#define A10 (-1.4395689010006300972897242599644187925052133723991E-08L)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (-5.0520368840771471019260714782983799039378841018195E+00L)
#define B02 (+1.0898321895713897804124065923952863331701658271036E+01L)
#define B03 (-1.3092247134376956918898396464575318896149187681852E+01L)
#define B04 (+9.5742389671696084211774923388460006482724004930504E+00L)
#define B05 (-4.3733964788946991051842830799388528538640345872618E+00L)
#define B06 (+1.2301201331307402226173942747350430379312246911674E+00L)
#define B07 (-2.0136122800458529819482093142907466747356969631875E-01L)
#define B08 (+1.6895822615674211259374193380886392025221874934074E-02L)
#define B09 (-5.2790434989234571768233880693275649225164361016099E-04L)

/*  Helper macro for evaluating the numerator of the minimax approximation.   */
#define TMPL_NUM_EVAL(z) \
A00 + z * (\
    A01 + z * (\
        A02 + z * (\
            A03 + z * (\
                A04 + z * (\
                    A05 + z * (\
                        A06 + z * (\
                            A07 + z * (\
                                A08 + z * (\
                                    A09 + z * A10\
                                )\
                            )\
                        )\
                    )\
                )\
            )\
        )\
    )\
)

/*  Helper macro for evaluating the denominator of the minimax approximation. */
#define TMPL_DEN_EVAL(z) \
B00 + z * (\
    B01 + z * (\
        B02 + z * (\
            B03 + z * (\
                B04 + z * (\
                    B05 + z * (\
                        B06 + z * (\
                            B07 + z * (\
                                B08 + z * B09\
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

/*  Coefficients for the numerator of the rational Remez approximation.       */
#define A00 (+1.6666666666666666669358251569918878879469428787517E-01L)
#define A01 (-3.8389959330064801633957316791498312050461432353735E-01L)
#define A02 (+3.0547782594489126974452795898650361768106374842061E-01L)
#define A03 (-9.6693903957970233513560068950894744129545091345099E-02L)
#define A04 (+9.9046992158124318479015459726916467353531438792779E-03L)
#define A05 (-6.0191388460719976267215658776043393329630608370599E-05L)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (-2.7533975598038879629225326945714821029486282580587E+00L)
#define B02 (+2.8040387147239354837985808459905056285894840498319E+00L)
#define B03 (-1.2867553085203313318427630256711838358842331620885E+00L)
#define B04 (+2.5507476114072845744059779749809314576920676554100E-01L)
#define B05 (-1.6150977641176191121647766309125267917291259825067E-02L)

/*  Helper macro for evaluating the numerator of the minimax approximation.   */
#define TMPL_NUM_EVAL(z) \
A00 + z * (A01 + z * (A02 + z * (A03 + z * (A04 + z * A05))))

/*  Helper macro for evaluating the denominator of the minimax approximation. */
#define TMPL_DEN_EVAL(z) \
B00 + z * (B01 + z * (B02 + z * (B03 + z * (B04 + z * B05))))

#endif
/*  End of 80-bit extended / portable version.                                */

/*  Computes a rational Remez approximation for (asin(x) - x) / x.            */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_Arcsin_Aux_Rat_Remez(const long double x_sq)
TMPL_UNSEQUENCED
{
    /*  Evaluate the rational Remez approximation using Horner's method.      */
    const long double num = TMPL_NUM_EVAL(x_sq);
    const long double den = TMPL_DEN_EVAL(x_sq);
    const long double rat = num / den;

    /*  (asin(x) - x) / x is given by scaling the rational function by x^2.   */
    return x_sq * rat;
}
/*  End of tmpl_LDouble_Arcsin_Aux_Rat_Remez.                                 */

/*  Undefine everything to avoid collisions with other macros.                */
#include <libtmpl/include/tmpl_math_undef.h>
