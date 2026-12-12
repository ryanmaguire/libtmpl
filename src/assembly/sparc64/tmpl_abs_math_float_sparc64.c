/*  TMPL_ALWAYS_INLINE macro found here.                                      */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Function prototype / forward declaration.                                 */
extern float tmpl_Float_Abs(const float x);

TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
float
tmpl_Float_Abs(const float x)
TMPL_UNSEQUENCED
{
    float abs_x;
    __asm__("fabss %0, %1" : "=f" (abs_x) : "f" (x));
    return abs_x;
}

