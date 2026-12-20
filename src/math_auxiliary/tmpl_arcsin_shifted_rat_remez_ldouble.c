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

/*  asin(5/8) split into a high and low part for extra accuracy.              */
#define ASIN_5_8_HI (+6.75131532937031653140991238615243E-01L)
#define ASIN_5_8_LO (-5.93193497332085475014956678498079E-18L)

/*  128-bit double-double, degrees (10, 8) and (11, 9).                       */
#elif TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_DOUBLEDOUBLE

/******************************************************************************
 *                       128-Bit Double-Double Version                        *
 ******************************************************************************/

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

/*  asin(9/16) split as hi + lo to extra precision.                           */
#define ASIN_9_16_HI (+5.9740641664535021430068942316360391941998386755586E-01L)
#define ASIN_9_16_LO (+3.1209431206447245570868920299111876808760390972139E-21L)

/*  asin(11/16) split as hi + lo to extra precision.                          */
#define ASIN_11_16_HI (+7.580407654262359604373927579601399884268175810575E-01L)
#define ASIN_11_16_LO (+1.957955302099292832976361823296605795255258622173E-20L)

#endif

/*  64-bit long double uses one interval, the same as double.                 */
#if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_64_BIT

TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_Arcsin_Shifted_Rat_Remez(const long double x)
TMPL_UNSEQUENCED
{
    /*  asin(5/8) to extra precision using two doubles.                       */
    const long double asin_five_eigths_hi = ASIN_5_8_HI;
    const long double asin_five_eigths_lo = ASIN_5_8_LO;

    /*  The approximation is centered about 5/8, compute the shift.           */
    const long double h = x - 0.625L;

    /*  Evaluate the rational Remez approximation.                            */
    const long double rat = tmpl_LDouble_Arcsin_Aux_Shifted_Rat_Remez(x);

    /*  The approximation is for asin(x) - asin(5/8) - 1.25 * (x - 5/8).      *
     *  Compute asin(x) from this.                                            */
    const long double low_bits = asin_five_eigths_lo + rat;
    return asin_five_eigths_hi + (1.25L * h + low_bits);
}
/*  End of tmpl_Double_Arcsin_Aux_Shifted_Rat_Remez.                          */

#else
/*  Else for #if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_64_BIT.                    */

/*  Computes a degree (6, 6) Remez approximation for asin(x) on [1/2, 3/4].   */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_Arcsin_Shifted_Rat_Remez(const long double x)
TMPL_UNSEQUENCED
{
    const long double r = tmpl_LDouble_Arcsin_Aux_Shifted_Rat_Remez(x);

    /*  Left half, 1/2 <= x < 5/8, centered at 9/16.                          */
    if (x < 0.625L)
    {
        const long double h = x - 0.5625L;
        const long double low_bits = ASIN_9_16_LO + r;
        return ASIN_9_16_HI + (1.25L * h + low_bits);
    }

    /*  Right half, 5/8 <= x <= 3/4, centered at 11/16.                       */
    else
    {
        const long double h = x - 0.6875L;
        const long double low_bits = ASIN_11_16_LO + r;
        return ASIN_11_16_HI + (1.375L * h + low_bits);
    }
}
/*  End of tmpl_Double_Arcsin_Aux_Shifted_Rat_Remez.                          */

#endif
/*  End of #if TMPL_LDOUBLE_TYPE == TMPL_LDOUBLE_64_BIT.                      */

/*  Undefine everything to avoid collisions with other macros.                */
#include <libtmpl/include/tmpl_math_undef.h>
