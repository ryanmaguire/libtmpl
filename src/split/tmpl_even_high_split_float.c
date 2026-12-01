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
 *                         tmpl_even_high_split_float                         *
 ******************************************************************************
 *  Purpose:                                                                  *
 *      Retrieves the higher order bits of a float by splitting.              *
 ******************************************************************************
 *                             DEFINED FUNCTIONS                              *
 ******************************************************************************
 *  Function Name:                                                            *
 *      tmpl_Float_Even_High_Split                                            *
 *  Purpose:                                                                  *
 *      Returns the input x rounded to its higher order bits. The split is    *
 *      performed evenly down the middle so that x_hi and x_lo both have the  *
 *      same number of bits of x.                                             *
 *  Arguments:                                                                *
 *      x (const float):                                                      *
 *          A real number.                                                    *
 *  Output:                                                                   *
 *      x_hi (float):                                                         *
 *          The high part of x.                                               *
 *  Called Functions:                                                         *
 *      src/split/                                                            *
 *          tmpl_Float_High_Split:                                            *
 *              Performs a general split and returns the high part.           *
 *  Method:                                                                   *
 *      Assuming IEEE-754 format, we set splitter = 2^12 + 1 and compute:     *
 *                                                                            *
 *          x_hi = (splitter * x) - ((splitter * x) - x)                      *
 *                                                                            *
 *      If (floating-point) arithmetic were associative, this would cancel    *
 *      yielding x_hi = x. Since (floating-point) arithmetic is not           *
 *      associative, this has the effect of zeroing out the lower bits of x.  *
 *      In particular, if float has a 23-bit mantissa, then x_hi has the      *
 *      upper 12 bits stored in it, correctly rounded.                        *
 *  References:                                                               *
 *      1.) Hida, Y., Li, X., Bailey, D. (May 2008).                          *
 *          Library for Double-Double and Quad-Double Arithmetic              *
 *                                                                            *
 *      2.) Schewchuk, J. (October 1997).                                     *
 *          Adaptive Precision Floating-Point Arithmetic                      *
 *          and Fast Robust Geometric Predicates.                             *
 *          Discrete & Computational Geometry Vol 18, Number 3: Pages 305-363 *
 ******************************************************************************
 *                                DEPENDENCIES                                *
 ******************************************************************************
 *  1.) tmpl_config.h:                                                        *
 *          Contains the TMPL_ALWAYS_INLINE macro.                            *
 *  2.) tmpl_attributes.h:                                                    *
 *          Provides optional C23 attributes for optimization.                *
 *  3.) tmpl_attributes.h:                                                    *
 *          Provides optional C23 attributes for optimization.                *
 *  4.) tmpl_split.h:                                                         *
 *          Function prototype / forward declaration provided here.           *
 ******************************************************************************
 *  Author:     Ryan Maguire                                                  *
 *  Date:       August 28, 2024                                               *
 ******************************************************************************
 *                              Revision History                              *
 ******************************************************************************
 *  2026/07/07: Ryan Maguire                                                  *
 *      Merged inline and non-inline versions, added asm versions.            *
 *  2026/12/01: Ryan Maguire                                                  *
 *      Made this function call the general splitting function. Removed       *
 *      TMPL_VOLATILE.                                                        *
 ******************************************************************************/

/*  TMPL_ALWAYS_INLINE macro found here.                                      */
#include <libtmpl/include/tmpl_config.h>

/*  Macros providing C23 attributes (for optimization) are found here.        */
#include <libtmpl/include/tmpl_attributes.h>

/*  Function prototype found here.                                            */
#include <libtmpl/include/tmpl_split.h>

/*  Function for splitting a float evenly down the middle.                    */
TMPL_CONST_FUNC
TMPL_ALWAYS_INLINE
float
tmpl_Float_Even_High_Split(const float x)
TMPL_UNSEQUENCED
{
    /*  The splitting factor is 2^12 + 1.                                     */
    const float splitter = 4097.0F;

    /*  Use the general splitting function and return.                        */
    return tmpl_Float_High_Split(x, splitter);
}
/*  End of tmpl_Float_Even_High_Split.                                        */
