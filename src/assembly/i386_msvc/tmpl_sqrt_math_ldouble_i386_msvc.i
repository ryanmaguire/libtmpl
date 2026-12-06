;------------------------------------------------------------------------------;
;                                   LICENSE                                    ;
;------------------------------------------------------------------------------;
;   This file is part of libtmpl.                                              ;
;                                                                              ;
;   libtmpl is free software: you can redistribute it and/or modify it         ;
;   under the terms of the GNU General Public License as published by          ;
;   the Free Software Foundation, either version 3 of the License, or          ;
;   (at your option) any later version.                                        ;
;                                                                              ;
;   libtmpl is distributed in the hope that it will be useful,                 ;
;   but WITHOUT ANY WARRANTY; without even the implied warranty of             ;
;   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the              ;
;   GNU General Public License for more details.                               ;
;                                                                              ;
;   You should have received a copy of the GNU General Public License          ;
;   along with libtmpl.  If not, see <https://www.gnu.org/licenses/>.          ;
;------------------------------------------------------------------------------;
;                               tmpl_sqrt_ldouble                              ;
;------------------------------------------------------------------------------;
;   Purpose:                                                                   ;
;       Contains code for computing square roots at long double precision.     ;
;------------------------------------------------------------------------------;
;   Author:     Ryan Maguire                                                   ;
;   Date:       December 5, 2026                                               ;
;------------------------------------------------------------------------------;
.686
.xmm
.model flat
option casemap:none
.code

PUBLIC _tmpl_LDouble_Sqrt

_tmpl_LDouble_Sqrt PROC

    ; The argument x sits on the stack, just above the return address.
    movsd xmm0, qword ptr [esp + 4]

    ; Compute y = sqrt(x), correctly rounded to 64-bit double precision.
    sqrtsd xmm0, xmm0

    ; MSVC treats long double the same as 64-bit double. Doubles are returned
    ; in st(0). Reuse the argument's slot to get y there.
    movsd qword ptr [esp + 4], xmm0
    fld qword ptr [esp + 4]
    ret

_tmpl_LDouble_Sqrt ENDP

END
