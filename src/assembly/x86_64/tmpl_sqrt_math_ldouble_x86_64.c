/*  TMPL_ALWAYS_INLINE macro found here.                                      */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Function prototype / forward declaration.                                 */
extern long double tmpl_LDouble_Sqrt(const long double x);

TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_Sqrt(const long double x)
TMPL_UNSEQUENCED
{
    long double sqrt_x;
    __asm__("fsqrt\n\t" : "=t" (sqrt_x) : "0" (x));
    return sqrt_x;
}

