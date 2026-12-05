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
 ******************************************************************************
 *                             tmpl_floor_ldouble                             *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Computes the floor function at long double precision.                 *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_LDouble_Floor                                                    *
 *  Purpose:                                                                  *
 *      Computes y = floor(x), the largest integer less than or equal to x.   *
 *  Arguments:                                                                *
 *      x (long double):                                                      *
 *          A real number.                                                    *
 *  Output:                                                                   *
 *      floor_x (long double):                                                *
 *          The floor of x at long double precision.                          *
 *  Called Instructions:                                                      *
 *      fnstcw / fldcw:                                                       *
 *          Store and load the FPU control word.                              *
 *      fldt:                                                                 *
 *          Load an 80-bit extended-precision value onto the FPU stack.       *
 *      frndint:                                                              *
 *          Round to an integer using the current rounding mode.              *
 *      movzwl:                                                               *
 *          Moves a word and extends its size by padding zeros.               *
 *      movw:                                                                 *
 *          Moves a word.                                                     *
 *      andb:                                                                 *
 *          Performs bit-wise and on a register.                              *
 *      orb:                                                                  *
 *          Performs bit-wise or on a register.                               *
 *      fstpt:                                                                *
 *          Store an 80-bit extended precision value from st(0) into memory   *
 *          and then pop the FPU stack (Windows version only).                *
 *      movq:                                                                 *
 *          Copies the output pointer into rax (Windows version only).        *
 *  Method:                                                                   *
 *      Set the rounding mode to "towards negative infinity", and then round  *
 *      the input to an integer.                                              *
 *  Notes:                                                                    *
 *      1.) frndint correctly handles NaN, infinity, and signed zero.         *
 *                                                                            *
 *      2.) frndint raises the inexact flag when x is not an integer.         *
 ******************************************************************************
 *                                DEPENDENCIES                                *
 ******************************************************************************
 *  1.) tmpl_x86_64_asm.h:                                                    *
 *          Provides x86_64 / amd64 helper macros to improve portability.     *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       November 10, 2024                                             *
 ******************************************************************************
 *                              Revision History                              *
 ******************************************************************************
 *  2026/05/22: Ryan Maguire                                                  *
 *      Added comments, updated docstring, created MinGW version.             *
 ******************************************************************************/

/*  Helper macros found here.                                                 */
#include "tmpl_x86_64_asm.h"

/*  Long double precision floor function for x86_64 machines.                 */
ASM_BEGIN(tmpl_LDouble_Floor)

    /*  When using MinGW, MSYS2, or Cygwin on Microsoft Windows, the          *
     *  implementation of long double differs from regular GNU / Linux,       *
     *  FreeBSD, or macOS systems. Check for this.                            */
#if defined(_WIN64) || defined(__CYGWIN__)

    /*  MinGW and Cygwin use the Windows x64 ABI for 80-bit long double:      *
     *      rdx = pointer to the input.                                       *
     *      rcx = pointer to the output.                                      *
     *  rax must equal the original rcx on return. There is no red zone, but  *
     *  the caller always reserves 32 bytes of "home" space directly above    *
     *  the return address, 8(%rsp) to 39(%rsp), which we may use as scratch. *
     *  Load the input onto the FPU stack.                                    */
    fldt (%rdx)

    /*  The rest of the algorithm mimics the GNU / Linux, FreeBSD, and macOS  *
     *  version provided below. Save the original control word so that we     *
     *  can restore it later. It is stored in the scratch space.              */
    fnstcw 8(%rsp)

    /*  rcx is a pointer to the output. Move this into rax. rax must equal    *
     *  the original rcx on return, hence we perform this move now.           */
    movq %rcx, %rax

    /*  Load the control word into a register so that we may edit it.         */
    movzwl 8(%rsp), %edx

    /*  The rounding mode is governed by the 11th and 12th bits, which        *
     *  correspond to the 3rd and 4th bits of the high part (dh). Clear these *
     *  bits. This corresponds to the bit-mask 11110011_2, which is 0xF3 in   *
     *  hexadecimal. Use bit-wise and with this value.                        */
    andb $0xF3, %dh

    /*  Set the 3rd bit, which sets the rounding mode to round towards        *
     *  negative infinity.                                                    */
    orb $0x04, %dh

    /*  Store the modified control word so that the FPU can use it.           */
    movw %dx, 10(%rsp)

    /*  Set the FPU to round towards negative infinity.                       */
    fldcw 10(%rsp)

    /*  With the control word set, we can compute floor(x).                   */
    frndint

    /*  Restore the original FPU control word before returning.               */
    fldcw 8(%rsp)

    /*  For the caller, rcx points to the output. Store the result there.     */
    fstpt (%rcx)

#else
/*  Else for #if defined(_WIN64) || defined(__CYGWIN__).                      */

    /*  Save the current FPU control word so that we may restore it before    *
     *  returning to the caller. The 16-bit control word occupies bytes -10   *
     *  and -9.                                                               */
    fnstcw -10(%rsp)

    /*  Load the input onto the FPU stack.                                    */
    fldt 8(%rsp)

    /*  Edit the control word so that the rounding mode in the FPU is         *
     *  towards negative infinity. First, pull the control word into the eax  *
     *  register so we can edit it.                                           */
    movzwl -10(%rsp), %eax

    /*  The rounding mode is governed by the 11th and 12th bits, which        *
     *  correspond to the 3rd and 4th bits of the high part (ah). Clear these *
     *  bits. This corresponds to the bit-mask 11110011_2, which is 0xF3 in   *
     *  hexadecimal. Use bit-wise and with this value.                        */
    andb $0xF3, %ah

    /*  Set the 3rd bit, which sets the rounding mode to round towards        *
     *  negative infinity.                                                    */
    orb $0x04, %ah

    /*  Store the modified control word so that the FPU can use it.           */
    movw %ax, -12(%rsp)

    /*  Set the FPU to round towards negative infinity.                       */
    fldcw -12(%rsp)

    /*  Round the top of the FPU stack towards an integer in the current      *
     *  rounding mode. Since we've set this to "towards negative infinity",   *
     *  this instruction computes floor(x).                                   */
    frndint

    /*  Restore the original FPU control word before returning.               */
    fldcw -10(%rsp)

#endif
/*  End of #if defined(_WIN64) || defined(__CYGWIN__).                        */

    /*  We have now computed floor(x). Return to the caller.                  */
    ret

ASM_END(tmpl_LDouble_Floor)
