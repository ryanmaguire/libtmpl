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
 *                  tmpl_arcsin_aux_shifted_rat_remez_ldouble                 *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes a degree (6, 6) rational Remez approximation for asin(x)     *
 *      centered about 5/8 on the interval [1/2, 3/4].                        *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_LDouble_Arcsin_Aux_Shifted_Rat_Remez                             *
 *  Purpose:                                                                  *
 *      Computes a degree (6, 6) rational Remez approximation for asin(x)     *
 *      on the interval [1/2, 3/4] by shifting the input by 5/8.              *
 *  Arguments:                                                                *
 *      x (const long double):                                                *
 *          A real number in the interval [1/2, 3/4].                         *
 *  Output:                                                                   *
 *      asin_x (long double):                                                 *
 *          asin(x) to long double precision.                                 *
 *  Called Functions:                                                         *
 *      None.                                                                 *
 *  Method:                                                                   *
 *      The coefficients for the degree (M, N) rational Remez approximation   *
 *      on the interval [-1/8, 1/8] for the function                          *
 *                                                                            *
 *                 asin(h + 5/8) - asin(5/8)                                  *
 *          f(h) = -------------------------                                  *
 *                             h                                              *
 *                                                                            *
 *      have been pre-computed. asin(x) is computed by setting x = 5/8 + h    *
 *      and evaluating                                                        *
 *                                                                            *
 *          asin(x) = asin(5/8) + h * (5/4 + r(h))                            *
 *                  = asin_5_8_hi + (5/4 * h + (asin_5_8_lo + h * r(h)))      *
 *                                                                            *
 *      where r is the rational Remez approximation, and asin(5/8) is split   *
 *      into asin_5_8_hi + asin_5_8_lo for improved accuracy. The degree of   *
 *      the approximation depends on how long double is implemented:          *
 *                                                                            *
 *                                                                            *
 *          long double           |  M |  N                                   *
 *          --------------------------------                                  *
 *          64-bit double         |  6 |  6                                   *
 *          80-bit extended       |  8 |  7                                   *
 *          128-bit double-double | 12 | 12                                   *
 *          128-bit quadruple     | 14 | 12                                   *
 *                                                                            *
 *      r(h) is computed by shifting h into the interval [0, 1/4] using       *
 *      x_shift = 3/4 - x. This is done to avoid large coefficients with      *
 *      alternating signs in the numerator and denominator for the rational   *
 *      Remez approximation. Performing this extra shift let's us keep the    *
 *      error under 1 ULP.                                                    *
 *  Notes:                                                                    *
 *      1.) Accurate to long double precision for 1/2 <= x <= 3/4. There are  *
 *          no checks that the input falls within this interval.              *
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

#if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_64_BIT

/******************************************************************************
 *                           64-Bit Double Version                            *
 ******************************************************************************/

/*  Coefficients for the numerator of the rational Remez approximation.       */
#define A00 (+1.3344436835559470181944570858478045610223674802547E-01L)
#define A01 (-1.6772476280551189483947588434919815237044579521910E-01L)
#define A02 (-3.5484410708971807655764324127879999963984464758456E+00L)
#define A03 (-1.3877284047956502473940862604987224281359489576496E+00L)
#define A04 (+1.3353582248230150834252127004933259909695048992442E+01L)
#define A05 (+5.2816927190723159394131584714077463817409773798007E+00L)
#define A06 (-6.2294513844092583815083408504908492561226544871481E+00L)

/*  Coefficients for the denominator of the rational Remez approximation.     */
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (+6.4415114495810974232695178239137507000710128660032E+00L)
#define B02 (+6.8973788503540548432955008266661483999592916105212E+00L)
#define B03 (-2.2112871765085653299987990735108412704345854998925E+01L)
#define B04 (-3.7991926978138930807745719879683726899419299958657E+01L)
#define B05 (-1.8666229912163494499543489183344368787116682149742E+00L)
#define B06 (+8.4532104186086278322297790835068326193171555615099E+00L)

/*  Helper macro for evaluating the numerator using Horner's method.          */
#define TMPL_NUM_EVAL(z) \
A00 + z * (\
    A01 + z * (\
        A02 + z * (\
            A03 + z * (\
                A04 + z * (\
                    A05 + z * A06\
                )\
            )\
        )\
    )\
)

/*  Helper macro for evaluating the denominator using Horner's method.        */
#define TMPL_DEN_EVAL(z) \
B00 + z * (\
    B01 + z * (\
        B02 + z * (\
            B03 + z * (\
                B04 + z * (\
                    B05 + z * B06\
                )\
            )\
        )\
    )\
)

/*  asin(5/8) split into a high and low part for extra accuracy.              */
#define ASIN_5_8_HI (+6.75131532937031653140991238615243E-01L)
#define ASIN_5_8_LO (-5.93193497332085475014956678498079E-18L)

/*  128-bit double-double, degrees (10, 8) and (11, 9).                       */
#elif TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_DOUBLEDOUBLE

/******************************************************************************
 *                       128-Bit Double-Double Version                        *
 ******************************************************************************/

/*  Coefficients for the numerator of the Remez approximation on [1/2, 5/8].  */
#define A00 (+6.5341016883920761535552448276543480793538766620069E-02L)
#define A01 (-1.2305335488168383957068358013813945622253617421705E-01L)
#define A02 (-9.0664293414141244993895827804970061460406153167887E+00L)
#define A03 (-5.9848376264241557018086797973596701765455362292328E+01L)
#define A04 (-1.5959417458509632808635551948425760694079578786647E+02L)
#define A05 (-1.6510433404871150358434454495306492947112805032391E+02L)
#define A06 (+1.9101794858941282757451883316684544116691261597166E+01L)
#define A07 (+1.1942175814052191833880388123419851028905388957844E+02L)
#define A08 (+1.7095199608741539005036243594804545319414240018191E+01L)
#define A09 (-2.3460518793832152950250908647976284545649221416972E+01L)
#define A10 (-3.7923268565962075030565539298786725989521553979359E-01L)
#define A11 (+2.4846989484793259699182042590634226773163814494437E-01L)

/*  Coefficients for the denominator of the Remez approximation on [1/2, 5/8].*/
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (+1.5629028996906067462787738494311803890438812453581E+01L)
#define B02 (+9.7820158918867792161532879832549005907268897100690E+01L)
#define B03 (+3.0792298333496720823797774331273400294116041570175E+02L)
#define B04 (+4.8777782468598886711617748297330492823478138315181E+02L)
#define B05 (+2.8449243003149043516511105237667044004387958128888E+02L)
#define B06 (-1.4100286996943428978296371508178042301526704675194E+02L)
#define B07 (-1.9553800314908270069158505350736940027504959504222E+02L)
#define B08 (-3.6435495529815165971678923723743967974383488683466E+00L)
#define B09 (+2.6801285329706970712057453610135203876989976933091E+01L)

/*  Coefficients for the numerator of the Remez approximation on [5/8, 3/4].  */
#define C00 (-6.3981393330970735160656158377674445549751615311928E-03L)
#define C01 (-6.5632560050408803869798553941523774124448530572946E-01L)
#define C02 (-4.6502421737741442563076285110996395258416762172229E+00L)
#define C03 (-1.1648474957038816100858395538772629964644985159162E+01L)
#define C04 (-9.5441883413608845516327937040999063993933255555466E+00L)
#define C05 (+4.4919969910726736391452027577154004002578534794005E+00L)
#define C06 (+8.2903285283104213390864647646615282461512000108946E+00L)
#define C07 (+1.5852112834391357532744144367230013273119293827888E-01L)
#define C08 (-1.6065583791912718417962965353616779189751317804993E+00L)
#define C09 (-1.1252243021118704730213735330199360605596015686319E-02L)
#define C10 (+1.6873111635465564500448265601261046974600922808140E-02L)

/*  Coefficients for the denominator of the Remez approximation on [5/8, 3/4].*/
#define C00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define C01 (+8.9950657725866367784959733592396696371064135622880E+00L)
#define C02 (+3.0450259138794910518126107974995721902894705293113E+01L)
#define C03 (+4.5256830621010561411551353384952600076938174156394E+01L)
#define C04 (+1.9752468792207933715101088486306732047074433352106E+01L)
#define C05 (-1.7762319188395007514278022306950683643375465624919E+01L)
#define C06 (-1.5895263814650833514034996327686453218932139942096E+01L)
#define C07 (+9.1991370825552035295769300540019841845465582618551E-01L)
#define C08 (+2.0855282348279043262018212061059288183246432088568E+00L)

/*  Macro for evaluating the numerator on [1/2, 5/8] using Horner's method.   */
#define TMPL_POLYA_EVAL(z) \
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

/*  Macro for evaluating the denominator on [1/2, 5/8] using Horner's method. */
#define TMPL_POLYB_EVAL(z) \
B00 + z * (\
    B01 + z * (\
        B02 + z * (\
            B03 + z * (\
                B04 + z * (\
                    B05 + z * (\
                        B06 + z * (\
                            B07 + z * (\
                                B08 +  z * B09\
                            )\
                        )\
                    )\
                )\
            )\
        )\
    )\
)

/*  Macro for evaluating the numerator on [5/8, 3/4] using Horner's method.   */
#define TMPL_POLYC_EVAL(z) \
C00 + z * (\
    C01 + z * (\
        C02 + z * (\
            C03 + z * (\
                C04 + z * (\
                    C05 + z * (\
                        C06 + z * (\
                            C07 + z * (\
                                C08 + z * (\
                                    C09 + z * C10\
                                )\
                            )\
                        )\
                    )\
                )\
            )\
        )\
    )\
)

/*  Macro for evaluating the denominator on [5/8, 3/4] using Horner's method. */
#define TMPL_POLYD_EVAL(z) \
D00 + z * (\
    D01 + z * (\
        D02 + z * (\
            D03 + z * (\
                D04 + z * (\
                    D05 + z * (\
                        D06 + z * (\
                            D07 + z * D08\
                        )\
                    )\
                )\
            )\
        )\
    )\
)

/*  asin(9/16) split as hi + lo for extra precision.                          */
#define ASIN_9_16_HI (+5.9740641664535021430381036628424296539958684123571E-01L)
#define ASIN_9_16_LO (+5.6785774839183500611054108423192290842024515433612E-33L)

/*  asin(11/16) split as hi + lo for extra precision.                         */
#define ASIN_11_16_HI (+7.580407654262359604569723109811356755131844294362E-01L)
#define ASIN_11_16_LO (-2.758756603230145709546291556273057119332963550840E-33L)

#elif TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_128_BIT

/******************************************************************************
 *                         128-Bit Quadruple Version                          *
 ******************************************************************************/

/*  Coefficients for the numerator of the Remez approximation on [1/2, 5/8].  */
#define A00 (+6.5341016883920761535552448276561946922650389359613E-02L)
#define A01 (-5.9192918448533960934266441226092013528254244544288E-02L)
#define A02 (-9.2306930422665578930536409665895067659205391727394E+00L)
#define A03 (-6.8518758657541851533975886745008791948713730558627E+01L)
#define A04 (-2.1245319772997507337282483939801606272950348513808E+02L)
#define A05 (-2.9446184906555512671071256859279437820131944094840E+02L)
#define A06 (-9.9919602648485987984031633695156373402972568261360E+01L)
#define A07 (+1.3794713452587451332149576453427670636965262842240E+02L)
#define A08 (+8.7876521166036838203652357361455532426279287642613E+01L)
#define A09 (-1.7022487797640767416225155757690813606582248893422E+01L)
#define A10 (-9.4792958806647126162319325560095326701837606415574E+00L)
#define A11 (+2.1122265995479936555540678958820964617105815475929E-01L)

/*  Coefficients for the denominator of the Remez approximation on [1/2, 5/8].*/
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (+1.6606369716084020340975866478122608948300978795334E+01L)
#define B02 (+1.1242167587977766674133340417198068941204266433139E+02L)
#define B03 (+3.9465150387268426099179876024381763589404816343385E+02L)
#define B04 (+7.4451129650687669268278972805930560364670467269850E+02L)
#define B05 (+6.6255689639535877476903817324487376005888939088430E+02L)
#define B06 (+6.1338031829071646163974881943347806332062050809512E+01L)
#define B07 (-2.8360648303714614153142513858438118768651060669103E+02L)
#define B08 (-1.1023723474087744665746250305793732323119620434026E+02L)
#define B09 (+2.5253236474456374920475616467624246535972978945630E+01L)
#define B10 (+9.2146405524775191102631280059170583134087781847194E+00L)

/*  Coefficients for the numerator of the Remez approximation on [5/8, 3/4].  */
#define C00 (-6.3981393330970735160656158377701330208220207906768E-03L)
#define C01 (-6.5874042028437932447964829320653221221420318903224E-01L)
#define C02 (-4.8945770114953701543847014084129082048878138144834E+00L)
#define C03 (-1.3061169994594032111604886277276194377375486836702E+01L)
#define C04 (-1.1908655799375792082262315389719211083332696765855E+01L)
#define C05 (+4.7032128102132369653120160922817488632696619779661E+00L)
#define C06 (+1.1230223217253815081670367507572903559624977137663E+01L)
#define C07 (+7.2349038377803810514430506979112639982717787840998E-01L)
#define C08 (-2.6749454297354801861306329218690828629847497062674E+00L)
#define C09 (-5.0382751361545680700061243423278412125898393232598E-02L)
#define C10 (+5.7381236609461623460376705341826170851032046014436E-02L)
#define C11 (-4.9845659639141491175340680369212661255715393196508E-03L)
#define C12 (+3.0120420514231175117847180843767319805634955196231E-03L)

/*  Coefficients for the denominator of the Remez approximation on [5/8, 3/4].*/
#define D00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define D01 (+9.3724910918196225692529969295597284864561658566175E+00L)
#define D02 (+3.3317092795881572097065617971405615204694969844967E+01L)
#define D03 (+5.2655763424843956870344882288170212668353486286842E+01L)
#define D04 (+2.5549354158533426702415640760418734879748660267091E+01L)
#define D05 (-2.2163371849961083217190452455077412913809525295463E+01L)
#define D06 (-2.2867959746412923834882167793286695467004559229138E+01L)
#define D07 (+1.0002371362268467264735171573575347010651377461263E+00L)
#define D08 (+3.7299081190058286028479219533852961585451733883332E+00L)

/*  Macro for evaluating the numerator on [1/2, 5/8] using Horner's method.   */
#define TMPL_POLYA_EVAL(z) \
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
                                        A10 + z*A11\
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

/*  Macro for evaluating the denominator on [1/2, 5/8] using Horner's method. */
#define TMPL_POLYB_EVAL(z) \
B00 + z * (\
    B01 + z * (\
        B02 + z * (\
            B03 + z * (\
                B04 + z * (\
                    B05 + z * (\
                        B06 + z * (\
                            B07 + z * (\
                                B08 + z * (\
                                    B09 + z * B10\
                                )\
                            )\
                        )\
                    )\
                )\
            )\
        )\
    )\
)

/*  Macro for evaluating the numerator on [5/8, 3/4] using Horner's method.   */
#define TMPL_POLYC_EVAL(z) \
C00 + z * (\
    C01 + z * (\
        C02 + z * (\
            C03 + z * (\
                C04 + z * (\
                    C05 + z * (\
                        C06 + z * (\
                            C07 + z * (\
                                C08 + z * (\
                                    C09 + z * (\
                                        C10 + z * (\
                                            C11 + z * C12\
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

/*  Macro for evaluating the denominator on [5/8, 3/4] using Horner's method. */
#define TMPL_POLYD_EVAL(z) \
D00 + z * (\
    D01 + z * (\
        D02 + z * (\
            D03 + z * (\
                D04 + z * (\
                    D05 + z * (\
                        D06 + z * (\
                            D07 + z * D08\
                        )\
                    )\
                )\
            )\
        )\
    )\
)

/*  asin(9/16) split as hi + lo for extra precision.                          */
#define ASIN_9_16_HI (+5.9740641664535021430381036628424864689292278358147E-01L)
#define ASIN_9_16_LO (-2.9158520239957054097240883063065054849483188742363E-36L)

/*  asin(11/16) split as hi + lo for extra precision.                         */
#define ASIN_11_16_HI (+7.580407654262359604569723109811328829147650679442E-01L)
#define ASIN_11_16_LO (+3.384181613134627738487646047508749254728383907194E-35L)

#else

/******************************************************************************
 *                         80-Bit Extended / Portable                         *
 ******************************************************************************/

/*  Coefficients for the numerator of the Remez approximation on [1/2, 5/8].  */
#define A00 (+6.5341016883920761501667283031324083219987598030046E-02L)
#define A01 (-5.4296054137085809626353310959674762230159272741796E-01L)
#define A02 (-6.2520104945739709049050351832267738673218773353188E+00L)
#define A03 (-1.4098638588283050492395036142583486794702400781944E+01L)
#define A04 (-3.9433588089148776275122738765291753714709157021322E+00L)
#define A05 (+7.8375374099860371436567116644384322188148799112020E+00L)
#define A06 (+4.0878636052492986423361920817273338680031182294511E-01L)
#define A07 (-3.0653384005312334937663808855768830450843257189286E-01L)

/*  Coefficients for the denominator of the Remez approximation on [1/2, 5/8].*/
#define B00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define B01 (+9.2026339618372774053427409530373978349301565473427E+00L)
#define B02 (+2.8352121350178793056068807845080975455375387888293E+01L)
#define B03 (+3.0122778779212079984654098335576861634443549739559E+01L)
#define B04 (-1.0115005323232671394558601094771031943320818831167E+00L)
#define B05 (-1.0959440697066519412371618844496190554780872091021E+01L)

/*  Coefficients for the numerator of the Remez approximation on [5/8, 3/4].  */
#define C00 (-6.3981393330970735597767798345633351922082126387186E-03L)
#define C01 (-6.3257746607783832284426755049245697498423359021860E-01L)
#define C02 (-2.2868888365780987071153518423393552841188473438717E+00L)
#define C03 (-1.6482353066261964014195767735461898937018147896012E+00L)
#define C04 (+1.0263089962045078283633977829046283413105464704758E+00L)
#define C05 (+6.2610645958632480997575746247323024200661522301149E-01L)
#define C06 (-4.9988813365674330318725341921072407355674527642826E-02L)

/*  Coefficients for the denominator of the Remez approximation on [5/8, 3/4].*/
#define D00 (+1.0000000000000000000000000000000000000000000000000E+00L)
#define D01 (+5.2833406615997026668349813791852237096769923194730E+00L)
#define D02 (+8.4330524747997164921964087072637336259880507275157E+00L)
#define D03 (+2.8979256579885801948171457105193869532654121724093E+00L)
#define D04 (-2.1732603131089477591973780536774203581512760783803E+00L)
#define D05 (-7.9104351233058095257030328947408627588443921426473E-01L)

/*  Macro for evaluating the numerator on [1/2, 5/8] using Horner's method.   */
#define TMPL_POLYA_EVAL(z) \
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

/*  Macro for evaluating the denominator on [1/2, 5/8] using Horner's method. */
#define TMPL_POLYB_EVAL(z) \
B00 + z * (\
    B01 + z * (\
        B02 + z * (\
            B03 + z * (\
                B04 + z * B05\
            )\
        )\
    )\
)

/*  Macro for evaluating the numerator on [5/8, 3/4] using Horner's method.   */
#define TMPL_POLYC_EVAL(z) \
C00 + z * (\
    C01 + z * (\
        C02 + z * (\
            C03 + z * (\
                C04 + z * (\
                    C05 + z * C06\
                )\
            )\
        )\
    )\
)

/*  Macro for evaluating the denominator on [5/8, 3/4] using Horner's method. */
#define TMPL_POLYD_EVAL(z) \
D00 + z * (\
    D01 + z * (\
        D02 + z * (\
            D03 + z * (\
                D04 + z * D05\
            )\
        )\
    )\
)

/*  asin(9/16) split as hi + lo to extra precision.                           */
#define ASIN_9_16_HI (+5.9740641664535021430068942316360391941998386755586E-01L)
#define ASIN_9_16_LO (+3.1209431206447245570868920299111876808760390972139E-21L)

/*  asin(11/16) split as hi + lo to extra precision.                          */
#define ASIN_11_16_HI (+7.580407654262359604373927579601399884268175810575E-01L)
#define ASIN_11_16_LO (+1.957955302099292832976361823296605795255258622173E-20L)

#endif

/*  64-bit long double uses one interval, the same as double.                 */
#if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_64_BIT

/*  Computes a degree (8, 5) Remez approximation for asin(x) on [1/2, 3/4].   */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_Arcsin_Aux_Shifted_Rat_Remez(const long double x)
TMPL_UNSEQUENCED
{
    /*  The Remez approximation is evaluated on the interval [0, 1/4], the    *
     *  The input lies in the interval [1/2, 3/4], shift by 3/4.              */
    const long double x_shift = 0.75L - x;

    /*  The approximation is centered about 5/8, compute the shift.           */
    const long double h = x - 0.625L;

    /*  Evaluate the rational Remez approximation using Horner's method.      */
    const long double num = TMPL_NUM_EVAL(x_shift);
    const long double den = TMPL_DEN_EVAL(x_shift);
    const long double rat = num / den;
    return h * rat;
}
/*  End of tmpl_LDouble_Arcsin_Aux_Shifted_Rat_Remez.                         */

/*  The other formats split the interval at 5/8.                              */
#else

TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_Arcsin_Aux_Shifted_Rat_Remez(const long double x)
TMPL_UNSEQUENCED
{
    /*  Left half, 1/2 <= x < 5/8, centered at 9/16.                          */
    if (x < 0.625L)
    {
        /*  Both differences are exact by the Sterbenz lemma.                 */
        const long double h = x - 0.5625L;
        const long double s = 0.625L - x;

        /*  Evaluate the rational Remez approximation using Horner's method.  */
        const long double num = TMPL_POLYC_EVAL(s);
        const long double den = TMPL_POLYD_EVAL(s);
        const long double rat = num / den;

        /*  Compute asin(x) from the rational approximation.                  */
        const long double low_bits = ASIN_9_16_LO + h * rat;
        return ASIN_9_16_HI + (1.25L * h + low_bits);
    }

    /*  Right half, 5/8 <= x <= 3/4, centered at 11/16.                       */
    else
    {
        /*  Different shift factor for the right half of the interval.        */
        const long double h = x - 0.6875L;
        const long double s = 0.75L - x;

        /*  Evaluate the rational Remez approximation using Horner's method.  */
        const long double num = TMPL_POLYA_EVAL(s);
        const long double den = TMPL_POLYB_EVAL(s);
        const long double rat = num / den;

        /*  Compute asin(x) from the rational approximation.                  */
        const long double low_bits = ASIN_11_16_LO + h * rat;
        return ASIN_11_16_HI + (1.375L * h + low_bits);
    }
}
/*  End of tmpl_LDouble_Arcsin_Aux_Shifted_Rat_Remez.                         */

#endif
/*  End of #if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_64_BIT.                      */

/*  Undefine everything to avoid collisions with other macros.                */
#include <libtmpl/include/tmpl_math_undef.h>

#undef ASIN_5_8_HI
#undef ASIN_5_8_LO
#undef ASIN_9_16_HI
#undef ASIN_9_16_LO
#undef ASIN_11_16_HI
#undef ASIN_11_16_LO
