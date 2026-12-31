/* 0x1007c1c0 t3dFloatFastCotangent: the cotangent of an angle (512 to the circle) from the table, which has one quarter of the circle.
   Only the whole part of the angle counts. The DLL's own mistake: it is right in the first quarter only. In the second it is that of the
   next angle; in the third and fourth the sign is wrong, and the number too, except at 448: at 32 it gives 2.414, as it should, but at
   288 -0.429 instead of 2.414, and at 416 2.414 instead of -0.414. Neither the DLL nor eqgame calls it. */
#include "Mfloat.h"

float t3dFloatFastCotangent(float angle)
{
    int i = (int)angle & 511;

    if ((i & 0x180) == 0x100 || (i & 0x180) == 0x80)
        return -t3dg_pMathVars->arcTanTree[~i & 127].cotangent;
    return t3dg_pMathVars->arcTanTree[i & 127].cotangent;
}
