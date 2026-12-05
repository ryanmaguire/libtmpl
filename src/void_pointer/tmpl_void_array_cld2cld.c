#include <libtmpl/include/compat/tmpl_cast.h>
#include <libtmpl/include/types/tmpl_complex_ldouble.h>
#include <libtmpl/include/types/tmpl_complex_function_ldouble.h>
#include <libtmpl/include/tmpl_void_pointer.h>
#include <stddef.h>

void
tmpl_Void_Array_CLD2CLD(const void * const in,
                        void * const out,
                        size_t length,
                        const tmpl_ComplexFunctionLongDouble func)
{
    /*  MSVC does not support newer standards of OpenMP, and thus we must use *
     *  signed integer types for the main loop.                               */
#if defined(_MSC_VER)
    const ptrdiff_t number_of_elements = TMPL_CAST(length, ptrdiff_t);
    ptrdiff_t n;
#else
    const size_t number_of_elements = length;
    size_t n;
#endif

    const tmpl_ComplexLongDouble * const z = in;
    tmpl_ComplexLongDouble * const w = out;

    if (!in || !out || !number_of_elements)
        return;

#ifdef _OPENMP
#pragma omp parallel for
#endif
    for (n = 0; n < number_of_elements; ++n)
        w[n] = func(z[n]);
}
