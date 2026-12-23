/******************************************************************************
 *                                  LICENSE                                   *
 ******************************************************************************
 *  This file is part of libtmpl.                                             *
 *                                                                            *
 *  libtmpl is free software: you can redistribute it and/or modify it        *
 *  under the terms of the GNU General Public License as published by         *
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
 ******************************************************************************/

/*  Include guard to prevent including this file twice.                       */
#ifndef TMPL_SIMD_CLONE_X86_64_H
#define TMPL_SIMD_CLONE_X86_64_H

/*  Helper macros found here.                                                 */
#include "../tmpl_x86_64_asm.h"

/*  Defines a function that simply jumps to another function.                 */
#define TMPL_JUMP(name, target)                                                \
ASM_BEGIN(name);                                                               \
    jmp target;                                                                \
ASM_END(name)

/*  Applies the forward macro above using the SIMD vector function name ABI.  */
#define TMPL_JUMP_SIMD(vabi, func)                                             \
    TMPL_JUMP(_ZGV##vabi##_##func, _ZGV##vabi##_##func##_SIMD)

/*  Provides all SIMD clones on x86-64 for a function double -> double.       */
#define TMPL_SIMD_CLONE_DOUBLE(func)                                           \
    TMPL_JUMP_SIMD(bN2v, func);                                                \
    TMPL_JUMP_SIMD(bM2v, func);                                                \
    TMPL_JUMP_SIMD(cN4v, func);                                                \
    TMPL_JUMP_SIMD(cM4v, func);                                                \
    TMPL_JUMP_SIMD(dN4v, func);                                                \
    TMPL_JUMP_SIMD(dM4v, func);                                                \
    TMPL_JUMP_SIMD(eN8v, func);                                                \
    TMPL_JUMP_SIMD(eM8v, func)

/*  Provides all SIMD clones on x86-64 for a function float -> float.         */
#define TMPL_SIMD_CLONE_FLOAT(func)                                            \
    TMPL_JUMP_SIMD(bN4v, func);                                                \
    TMPL_JUMP_SIMD(bM4v, func);                                                \
    TMPL_JUMP_SIMD(cN8v, func);                                                \
    TMPL_JUMP_SIMD(cM8v, func);                                                \
    TMPL_JUMP_SIMD(dN8v, func);                                                \
    TMPL_JUMP_SIMD(dM8v, func);                                                \
    TMPL_JUMP_SIMD(eN16v, func);                                               \
    TMPL_JUMP_SIMD(eM16v, func)

#endif
/*  End of include guard.                                                     */
