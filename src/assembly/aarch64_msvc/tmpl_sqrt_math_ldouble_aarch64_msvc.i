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
AREA |.text|, CODE, READONLY, ALIGN=4
EXPORT tmpl_LDouble_Sqrt

tmpl_LDouble_Sqrt PROC
    fsqrt d0, d0
    ret
tmpl_LDouble_Sqrt ENDP

END
