#include <libtmpl/include/compat/tmpl_cast.h>
#include <libtmpl/include/types/tmpl_complex_double.h>
#include <libtmpl/include/types/tmpl_complex_function_double.h>
#include <libtmpl/include/tmpl_void_pointer.h>
#include <stddef.h>

void
tmpl_Void_Array_CD2CD(const void * const in,
                      void * const out,
                      size_t length,
                      const tmpl_ComplexFunctionDouble func)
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

    const tmpl_ComplexDouble * const z = in;
    tmpl_ComplexDouble * const w = out;

    if (!in || !out || !number_of_elements)
        return;

#ifdef _OPENMP
#pragma omp parallel for
#endif
    for (n = 0; n < number_of_elements; ++n)
        w[n] = func(z[n]);
}
