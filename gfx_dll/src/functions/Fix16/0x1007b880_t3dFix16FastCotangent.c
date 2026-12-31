/* 0x1007b880 t3dFix16FastCotangent: the cotangent of a 16.16 angle (512 to the circle) from the table, which has one quarter of the
   circle. Only the whole part of the angle counts. The DLL's own mistake: it is right in the first quarter only. In the second it is that
   of the next angle; in the third and fourth the sign is wrong, and the number too, except at 448: at 32 it gives 2.414, as it should,
   but at 288 -0.429 instead of 2.414, and at 416 2.414 instead of -0.414. Neither the DLL nor eqgame calls it. */
#include "Fix16.h"

int t3dFix16FastCotangent(int angle)
{
    angle = (angle >> 16) & 511;
    if ((angle & 0x180) != 0x100 && (angle & 0x180) != 0x80)
        return t3dg_pMathVars->arcTanTree[angle & 127].cotangentFix16;
    return -t3dg_pMathVars->arcTanTree[~angle & 127].cotangentFix16;
}
