/*  TMPL_ALWAYS_INLINE macro found here.                                      */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Function prototype / forward declaration.                                 */
extern long double tmpl_LDouble_Abs(const long double x);

TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
long double
tmpl_LDouble_Abs(const long double x)
TMPL_UNSEQUENCED
{
    long double abs_x;
    __asm__("fabsd %0, %1" : "=f" (abs_x) : "f" (x));
    return abs_x;
}

