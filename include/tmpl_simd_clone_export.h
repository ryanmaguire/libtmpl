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
 *                           tmpl_simd_clone_export                           *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Provides macros for exporting the SIMD clones of one function under   *
 *      the vector function ABI names of another function.                    *
 ******************************************************************************
 *                               DEFINED MACROS                               *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       December 22, 2026                                             *
 ******************************************************************************/

/*  Include guard to prevent including this file twice.                       */
#ifndef TMPL_SIMD_CLONE_EXPORT_H
#define TMPL_SIMD_CLONE_EXPORT_H

/*  Macro for creating strings from inputs found here.                        */
#include <libtmpl/include/helper/tmpl_to_string.h>

/*  With -fcf-protection, functions reached via the PLT start with endbr64.   */
#ifdef __CET__
#define TMPL_SIMD_CLONE_ENTRY "endbr64\n\t"
#else
#define TMPL_SIMD_CLONE_ENTRY ""
#endif

/******************************************************************************
 *  Macro Name:                                                               *
 *      TMPL_SIMD_CLONE_ALIAS                                                 *
 *  Purpose:                                                                  *
 *      Adds the necessary assembly instruction for aliasing a SIMD clone.    *
 *  Arguments:                                                                *
 *      function (string literal):                                            *
 *          The name of the function that has a SIMD clone. function_SIMD     *
 *          must exist (possibly hidden).                                     *
 ******************************************************************************/
#define TMPL_SIMD_CLONE_ALIAS(vabi, func)                                      \
    ".hidden _ZGV" vabi "_" TMPL_TO_STRING(func##_SIMD) "\n\t"                 \
    ".globl _ZGV" vabi "_" TMPL_TO_STRING(func) "\n\t"                         \
    ".type _ZGV" vabi "_" TMPL_TO_STRING(func) ", @function\n\t"               \
    ".p2align 4\n"                                                             \
    "_ZGV" vabi "_" TMPL_TO_STRING(func) ":\n\t"                               \
    TMPL_SIMD_CLONE_ENTRY                                                      \
    "jmp _ZGV" vabi "_" TMPL_TO_STRING(func##_SIMD) "\n\t"                     \
    ".size _ZGV" vabi "_" TMPL_TO_STRING(func) ", "                            \
    ".-_ZGV" vabi "_" TMPL_TO_STRING(func) "\n\t"

/******************************************************************************
 *  Macro Name:                                                               *
 *      TMPL_SIMD_CLONE_EXPORT_DOUBLE                                         *
 *  Purpose:                                                                  *
 *      Exports x86-64 SIMD clones for functions double -> double.            *
 *  Arguments:                                                                *
 *      function (string literal):                                            *
 *          The name the function that has SIMD clones.                       *
 ******************************************************************************/
#define TMPL_SIMD_CLONE_EXPORT_DOUBLE(function)                                \
__asm__(                                                                       \
    ".pushsection .text\n\t"                                                   \
    TMPL_SIMD_CLONE_ALIAS("bN2v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("bM2v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("cN4v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("cM4v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("dN4v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("dM4v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("eN8v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("eM8v", function)                                    \
    ".popsection .text\n"                                                      \
)

/*  x86_64 SIMD clones of a function float -> float.                          */
#define TMPL_SIMD_CLONE_EXPORT_FLOAT(function)                                 \
__asm__(                                                                       \
    ".pushsection .text\n\t"                                                   \
    TMPL_SIMD_CLONE_ALIAS("bN4v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("bM4v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("cN8v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("cM8v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("dN8v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("dM8v", function)                                    \
    TMPL_SIMD_CLONE_ALIAS("eN16v", function)                                   \
    TMPL_SIMD_CLONE_ALIAS("eM16v", function)                                   \
    ".popsection .text\n"                                                      \
)

/*  Attributes used to hide the _SIMD versions of a function and to ensure    *
 *  function definition is not removed when optimizations are on.             */
#define TMPL_SIMD_CLONE_ATTRIBUTES __attribute__((used, visibility("hidden")))

#endif
/*  End of include guard.                                                     */
