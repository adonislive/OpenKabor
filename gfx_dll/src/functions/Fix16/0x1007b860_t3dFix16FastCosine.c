/* 0x1007b860 t3dFix16FastCosine: the cosine of a 16.16 angle (512 to the circle) from the table. Only the whole part of the angle counts.
   Neither the DLL nor eqgame calls it. */
#include "Fix16.h"

int t3dFix16FastCosine(int angle)
{
    return t3dg_pMathVars->cosineFix16[(angle >> 16) & 511];
}
