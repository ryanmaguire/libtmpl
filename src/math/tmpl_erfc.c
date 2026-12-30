/*  Header file which contains aliases for the function in the standard C     *
 *  library math.h. This allows compatibility of C89 and C99 math.h headers.  */
#include <libtmpl/include/tmpl_math.h>

float tmpl_Float_Erfc(float x)
{
    float erfc;

    /*  Erfcx overflows for large negative x and inf * 0 is NaN. erfc(x) is   *
     *  equal to 2 to single precision well before this happens.              */
    if (x < -4.0F)
        return 2.0F;

    erfc = tmpl_Float_Exp(-x*x)*tmpl_Float_Erfcx(x);

    return erfc;
}

double tmpl_Double_Erfc(double x)
{
    double erfc;

    /*  Erfcx overflows for large negative x and inf * 0 is NaN. erfc(x) is   *
     *  equal to 2 to double precision well before this happens.              */
    if (x < -6.0)
        return 2.0;

    erfc = tmpl_Double_Exp(-x*x)*tmpl_Double_Erfcx(x);

    return erfc;
}

long double tmpl_LDouble_Erfc(long double x)
{
    long double erfc;

    /*  Erfcx overflows for large negative x and inf * 0 is NaN. erfc(x) is   *
     *  equal to 2 to quadruple precision well before this happens.           */
    if (x < -9.0L)
        return 2.0L;

    erfc = tmpl_LDouble_Exp(-x*x)*tmpl_LDouble_Erfcx(x);

    return erfc;
}
