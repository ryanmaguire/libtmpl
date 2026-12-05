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
#ifndef TMPL_PPC64_ASM_H
#define TMPL_PPC64_ASM_H

/*  IBM AIX. Objects are XCOFF, not ELF. GCC and IBM OpenXL C work with this. */
#if defined(_AIX)

/*  Both compilers define __64BIT__ when 64-bit PowerPC is being used on AIX. */
#if defined(__64BIT__)
#define AIX_PTR .llong
#define AIX_DESC_ALIGN 3
#else
#define AIX_PTR .long
#define AIX_DESC_ALIGN 2
#endif

#define ASM_BEGIN(func)                 \
.globl func[DS];                        \
.globl .func;                           \
.toc;                                   \
.csect func[DS], AIX_DESC_ALIGN;        \
AIX_PTR .func, TOC[tc0], 0;             \
.csect .text[PR], 5;                    \
.align 4;                               \
.func:

/*  XCOFF has no .size, .type, or .note.GNU-stack. ASM_END is empty.          */
#define ASM_END(func)

/*  IBM PowerPC-64 little endian (ppc64le).                                   */
#elif __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__

#define ASM_BEGIN(func)                 \
.section ".text";                       \
.align 2;                               \
.p2align 4,,15;                         \
.globl func;                            \
.type func, @function;                  \
func:

#if defined(__ELF__)
#define ASM_END(func)                   \
.size func, . - func;                   \
.section .note.GNU-stack, "", %progbits
#else
#define ASM_END(func) .size func, . - func
#endif

/*  IBM PowerPC-64 big endian (ppc64).                                        */
#else

#define ASM_BEGIN(func)                 \
.section ".text";                       \
.align 2;                               \
.p2align 4,,15;                         \
.globl func;                            \
.section ".opd", "aw";                  \
.align 3;                               \
func:                                   \
.quad .L.func, .TOC.@tocbase, 0;        \
.previous;                              \
.type func, @function;                  \
.L.func:

#if defined(__ELF__)
#define ASM_END(func)                   \
.size func, . - .L.func;                \
.section .note.GNU-stack, "", %progbits
#else
#define ASM_END(func) .size func, . - func
#endif

#endif
/*  End of #if defined(_AIX).                                                 */

#endif
/*  End of include guard.                                                     */
