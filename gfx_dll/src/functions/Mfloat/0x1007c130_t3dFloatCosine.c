/* 0x1007c130 t3dFloatCosine: the cosine of an angle (512 to the circle), taken between two table entries: at most about 0.00002 off. The
   same text as interpolatedCosine in Mfloat.h, but through that the argument is copied first (10 bytes more). */
#include "Mfloat.h"

float t3dFloatCosine(float angle)
{
    int i;
    float part, a;

    if (angle < 0.0f)
        angle = -angle;
    i = (int)angle;
    part = angle - i;
    i &= 511;
    a = t3dg_pMathVars->cosine[i];
    if (i < 511)
        return a + (t3dg_pMathVars->cosine[i + 1] - a) * part;
    return a + (t3dg_pMathVars->cosine[0] - a) * part;
}
