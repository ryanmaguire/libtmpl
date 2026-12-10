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
 *                      tmpl_config_determine_msvc_arch                       *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Test program using MSVC intrinsics to determine which architecture    *
 *      flags can be passed to the compiler. This attempts to enable          *
 *      something similar to -march=native / -mcpu=native (GCC / Clang) for   *
 *      Windows users when compiling with MSVC.                               *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       December 10, 2026                                             *
 ******************************************************************************/

/*  __cpuid, __cpuidex, and _xgetbv are found here (MSVC intrinsics).         */
#include <intrin.h>

/*  puts provided here.                                                       */
#include <stdio.h>

/*  Macro for the Nth bit of a register.                                      */
#define TMPL_BIT(n) (1U << (n))

/*  Checks if every bit in the mask is set.                                   */
#define TMPL_HAS_ALL(reg, mask) (((reg) & (mask)) == (mask))

/*  cpuid check for SSE4.2 support (which implies SS4.1, SSE3, and SSE2).     */
#define TMPL_SSE4_2_SUPPORT \
    (TMPL_BIT(0) | TMPL_BIT(9) | TMPL_BIT(19) | TMPL_BIT(20) | TMPL_BIT(23))

/*  cpuid check for OSXSAVE.                                                  */
#define TMPL_OSXSAVE_SUPPORT (TMPL_BIT(27))

/*  cpuid check for if the operating system saves the XMM and YMM registers.  */
#define TMPL_YMM_SUPPORT (TMPL_BIT(1) | TMPL_BIT(2))

/*  cpuid check for if the operating system saves the ZMM registers.          */
#define TMPL_ZMM_SUPPORT \
    (TMPL_YMM_SUPPORT | TMPL_BIT(5) | TMPL_BIT(6) | TMPL_BIT(7))

/*  cpuid check for AVX, which implies SSE4.2 and everything before it.       */
#define TMPL_AVX_SUPPORT TMPL_BIT(28)

/*  cpuid checks for AVX2 support.                                            */
#define TMPL_LEAF1_AVX2_SUPPORT (TMPL_BIT(12) | TMPL_BIT(22) | TMPL_BIT(29))
#define TMPL_LEAF7_AVX2_SUPPORT (TMPL_BIT(3) | TMPL_BIT(5) | TMPL_BIT(8))
#define TMPL_LEAF81_LZCNT_SUPPORT (TMPL_BIT(5))

/*  cpuid check for AVX-512 support.                                          */
#define TMPL_AVX512_SUPPORT \
    (TMPL_BIT(16) | TMPL_BIT(17) | TMPL_BIT(28) | TMPL_BIT(30) | TMPL_BIT(31))

/*  CPUID leaf 7, sub-leaf 1, EDX: AVX10.                                     */
#define TMPL_AVX10_SUPPORT (TMPL_BIT(19))

/*  The four registers that are set by the CPUID instruction.                 */
struct tmpl_cpuid {
    unsigned int eax, ebx, ecx, edx;
};

/*  Function for getting the CPUID from a leaf / sub-leaf pair.               */
static struct tmpl_cpuid
tmpl_cpuid_from_leaf(const unsigned int leaf, const unsigned int sub_leaf)
{
    const int masked_leaf = (int)(leaf & 0x80000000U);
    const int signed_leaf = (int)leaf;
    const int signed_sub_leaf = (int)sub_leaf;
    struct tmpl_cpuid out = {0U, 0U, 0U, 0U};
    int regs[4];

    __cpuid(regs, masked_leaf);

    if ((unsigned int)regs[0] < leaf)
        return out;

    __cpuidex(regs, signed_leaf, signed_sub_leaf);

    out.eax = (unsigned int)regs[0];
    out.ebx = (unsigned int)regs[1];
    out.ecx = (unsigned int)regs[2];
    out.edx = (unsigned int)regs[3];
    return out;
}
/*  End of tmpl_cpuid_from_leaf.                                              */

/*  Returns a string with the architecture MSVC is able to compile for.       */
static const char *
tmpl_msvc_target_arch(void)
{
    /*  Get the CPUIDs.                                                       */
    const struct tmpl_cpuid leaf1 = tmpl_cpuid_from_leaf(1U, 0U);
    const struct tmpl_cpuid leaf7 = tmpl_cpuid_from_leaf(7U, 0U);
    const struct tmpl_cpuid leaf7_sub = tmpl_cpuid_from_leaf(7U, 1U);
    const struct tmpl_cpuid leaf81 = tmpl_cpuid_from_leaf(0x80000001U, 0U);
    const struct tmpl_cpuid leaf0x24 = tmpl_cpuid_from_leaf(0x24U, 0U);
    const double avx10_version = leaf0x24.ebx & 0xFFU;

    /*  This variable is only set once OSXSAVE is verified.                   */
    unsigned int xcr0;

    /*  Default is SSE2. Check for SSE4.2 support first.                      */
    if (!TMPL_HAS_ALL(leaf1.ecx, TMPL_SSE4_2_SUPPORT))
        return "SSE2";

    /*  Check for OSXSAVE before calling _xgetbv. _xgetbv is an illegal       *
     *  instruction without OSXSAVE.                                          */
    if (!TMPL_HAS_ALL(leaf1.ecx, TMPL_OSXSAVE_SUPPORT | TMPL_AVX_SUPPORT))
        return "SSE4.2";

    xcr0 = (unsigned int)_xgetbv(0);

    /*  If YMM registers are not saved, /arch:AVX is not supported.           */
    if (!TMPL_HAS_ALL(xcr0, TMPL_YMM_SUPPORT))
        return "SSE4.2";

    /*  Next check for AVX2 support. Fallback to AVX if this fails.           */
    if (!TMPL_HAS_ALL(leaf1.ecx, TMPL_LEAF1_AVX2_SUPPORT) ||
        !TMPL_HAS_ALL(leaf7.ebx, TMPL_LEAF7_AVX2_SUPPORT) ||
        !TMPL_HAS_ALL(leaf81.ecx, TMPL_LEAF81_LZCNT_SUPPORT))
        return "AVX";

    /*  AVX512 needs to be able to save to ZMM registers. Check for support.  */
    if (!TMPL_HAS_ALL(leaf7.ebx, TMPL_AVX512_SUPPORT) ||
        !TMPL_HAS_ALL(xcr0, TMPL_ZMM_SUPPORT))
        return "AVX2";

    /*  Lastly, check for AVX10 support. Fallback to AVX512 otherwise.        */
    if (leaf7.eax < 1U || !TMPL_HAS_ALL(leaf7_sub.edx, TMPL_AVX10_SUPPORT))
        return "AVX512";

    if (avx10_version >= 2U)
        return "AVX10.2";

    if (avx10_version == 1U)
        return "AVX10.1";

    /*  If the AVX10 variable is gibberish, fallback to AVX512.               */
    return "AVX512";
}
/*  End of tmpl_msvc_target_arch.                                             */

/*  Print the arch to stdout so that CMake (or similar) can capture it.       */
int main(void)
{
    const char * const target_arch = tmpl_msvc_target_arch();
    puts(target_arch);
    return 0;
}

