/* 0x1007c1a0 t3dFloatFastCosine: the cosine of an angle (512 to the circle) from the table. Only the whole part of the angle counts, so
   it can be 0.012 off. */
#include "Mfloat.h"

float t3dFloatFastCosine(float angle)
{
    return t3dg_pMathVars->cosine[(int)angle & 511];
}
