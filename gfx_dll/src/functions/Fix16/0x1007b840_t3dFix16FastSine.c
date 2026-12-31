/* 0x1007b840 t3dFix16FastSine: the sine of a 16.16 angle (512 to the circle) from the table. Only the whole part of the angle counts.
   Neither the DLL nor eqgame calls it. */
#include "Fix16.h"

int t3dFix16FastSine(int angle)
{
    return t3dg_pMathVars->sineFix16[(angle >> 16) & 511];
}
