/* 0x1007c110 t3dFloatFastSine: the sine of an angle (512 to the circle) from the table. Only the whole part of the angle counts, so it
   can be 0.012 off. */
#include "Mfloat.h"

float t3dFloatFastSine(float angle)
{
    return t3dg_pMathVars->sine[(int)angle & 511];
}
