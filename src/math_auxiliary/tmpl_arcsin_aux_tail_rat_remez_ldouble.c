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
 *                   tmpl_arcsin_aux_tail_rat_remez_ldouble                   *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes a rational Remez approximation for (asin(x) - x) / x at long *
 *      double precision.                                                     *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_LDouble_Arcsin_Aux_Tail_Rat_Remez                                *
 *  Purpose:                                                                  *
 *      Computes a rational Remez approximation for (asin(x) - x) / x at long *
 *      double precision with |x| < sqrt(1/8). This is used for the tail end  *
 *      function which computes asin(sqrt((1-x)/2)).                          *
 *  Arguments:                                                                *
 *      x_sq (const long double):                                             *
 *          The square of a real number in the interval [0, sqrt(1/8)].       *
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
 *          64-bit double         |  8 |  6                                   *
 *          80-bit extended       |  8 |  8                                   *
 *          128-bit double-double | 14 | 14                                   *
 *          128-bit quadruple     | 16 | 14                                   *
 *                                                                            *
 *      The polynomials are evaluated using Horner's method and then          *
 *      x^2 * r(x) is returned, where r is the rational Remez approximation.  *
 *  Notes:                                                                    *
 *      1.) Accurate to long double precision for |x| < sqrt(1/8). There are  *
 *          no checks that the input falls within this interval.              *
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
 *  Date:       December 17, 2026                                             *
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
#define A00 (+1.6666666666666665211226543031119528123058381963510E-01L)
#define A01 (-2.2908615476740579613641626843612531227319976419274E-01L)
#define A02 (+7.7506990944979664096691204617848720857701946239282E-02L)
#define A03 (-2.5909000590607495171633001731840356598785652409336E-03L)
#define A04 (-1.5345805723906458465803438959260520927506195662385E-04L)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (-1.8245169286045184811389275417810196981317901815789E+00L)
#define B02 (+1.0182174206979907402852031011044204008880248135351E+00L)
#define B03 (-1.6732501553907582822351208004106469062935388643098E-01L)

/*  Helper macro for evaluating the numerator of the minimax approximation.   */
#define TMPL_NUM_EVAL(z) A00 + z * (A01 + z * (A02 + z * (A03 + z * A04)))

/*  Helper macro for evaluating the denominator of the minimax approximation. */
#define TMPL_DEN_EVAL(z) B00 + z * (B01 + z * (B02 + z * B03))

/*  128-bit double-double, a few more terms.                                  */
#elif TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_DOUBLEDOUBLE

/******************************************************************************
 *                       128-Bit Double-Double Version                        *
 ******************************************************************************/

/*  Coefficients for the numerator of the rational Remez approximation.       */
#define A00 (+1.6666666666666666666666666666669344254087192617252E-01L)
#define A01 (-5.4604520958517250454598604186848948516143668874837E-01L)
#define A02 (+6.9811943293416015448457611940600644312918685999146E-01L)
#define A03 (-4.3840383417689519564193615874632245399357344897751E-01L)
#define A04 (+1.3918217952780911187555713381031352777583688947536E-01L)
#define A05 (-2.0409590628268014531804955968988153933416931013686E-02L)
#define A06 (+1.0242350185471715453883522584086380692699342901147E-03L)
#define A07 (-2.5064261072282100072019953644802517913536506701442E-06L)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (-3.7262712575110350272759162506705888755091161152579E+00L)
#define B02 (+5.5976815206277838320387615837656392993891064338306E+00L)
#define B03 (-4.3335629834629418969153246213307439197760189601631E+00L)
#define B04 (+1.8308526844239214512397154105274307224437480388690E+00L)
#define B05 (-4.0990433268790208822925336686302824807252694595323E-01L)
#define B06 (+4.2952061869218634523638217654341226737172667131877E-02L)
#define B07 (-1.4914098314598367972046324848922433361343366346465E-03L)

/*  Helper macro for evaluating the numerator of the minimax approximation.   */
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

/*  Helper macro for evaluating the denominator of the minimax approximation. */
#define TMPL_DEN_EVAL(z) \
B00 + z * (\
    B01 + z * (\
        B02 + z * (\
            B03 + z * (\
                B04 + z * (\
                    B05 + z * (\
                        B06 + z * B07\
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
#define A00 (+1.6666666666666666666666666666666639434325214010363E-01L)
#define A01 (-5.7942181976604362937800790916004924994912986409884E-01L)
#define A02 (+7.9697493355233050514711044226710206816120133017555E-01L)
#define A03 (-5.4910932063530919655802231906595350994960959311224E-01L)
#define A04 (+1.9702550491072716012038916849145093934290312986686E-01L)
#define A05 (-3.4296761907395507410493589326906971730188566951647E-02L)
#define A06 (+2.2486994170046898798050939983789947011254685859875E-03L)
#define A07 (-1.1618524426052518134362486720114784453960077049186E-05L)
#define A08 (-2.0664356272782699834149212234221320258774902346151E-07L)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (-3.9265309185962617762680474549665541326398230342995E+00L)
#define B02 (+6.2809313718251579730604268694734752101585462046640E+00L)
#define B03 (-5.2516173546044156723916238271702749217992994595473E+00L)
#define B04 (+2.4445294181211240875494502571142127419891520516356E+00L)
#define B05 (-6.2114377782572199563626118954021721165288632773860E-01L)
#define B06 (+7.7468269566521415481786391237706500591024759551754E-02L)
#define B07 (-3.4894585610286079047176819689129355133836579262408E-03L)

/*  Helper macro for evaluating the numerator of the minimax approximation.   */
#define TMPL_NUM_EVAL(z) \
A00 + z * (\
    A01 + z * (\
        A02 + z * (\
            A03 + z * (\
                A04 + z * (\
                    A05 + z * (\
                        A06 + z * (\
                            A07 + z * A08\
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
                        B06 + z * B07\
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
#define A00 (+1.6666666666666666674986483111500075728926454019022E-01L)
#define A01 (-2.8945801832615077588669318513702046611134829277190E-01L)
#define A02 (+1.5133239052287383931023739179691216104261135145501E-01L)
#define A03 (-2.3055958359411139365682395657406842555380211319852E-02L)
#define A04 (+2.1451610560740512032725332050897007661696748416690E-04L)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (-2.1867481099569040514056532012074771951955346196789E+00L)
#define B02 (+1.6241738497605861769106813524772236416075729963266E+00L)
#define B03 (-4.6576954832477951220920432370327788217381775613068E-01L)
#define B04 (+4.0229829121573767423620437374263743985810444727907E-02L)

/*  Helper macro for evaluating the numerator of the minimax approximation.   */
#define TMPL_NUM_EVAL(z) A00 + z * (A01 + z * (A02 + z * (A03 + z * A04)))

/*  Helper macro for evaluating the denominator of the minimax approximation. */
#define TMPL_DEN_EVAL(z) B00 + z * (B01 + z * (B02 + z * (B03 + z * B04)))

#endif
/*  End of 80-bit extended / portable version.                                */

/*  Computes a rational Remez approximation for (asin(x) - x) / x.            */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_Arcsin_Aux_Tail_Rat_Remez(const long double x_sq)
TMPL_UNSEQUENCED
{
    /*  Evaluate the rational Remez approximation using Horner's method.      */
    const long double num = TMPL_NUM_EVAL(x_sq);
    const long double den = TMPL_DEN_EVAL(x_sq);
    const long double rat = num / den;

    /*  (asin(x) - x) / x is given by scaling the rational function by x^2.   */
    return x_sq * rat;
}
/*  End of tmpl_LDouble_Arcsin_Aux_Tail_Rat_Remez.                            */

/*  Undefine everything to avoid collisions with other macros.                */
#include <libtmpl/include/tmpl_math_undef.h>
