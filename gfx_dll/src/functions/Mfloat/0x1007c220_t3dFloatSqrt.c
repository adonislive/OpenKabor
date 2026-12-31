/* 0x1007c220 t3dFloatSqrt: the square root, as x times 1 / square root (INV_SQRT in Mfloat.h), about as exact as a float can be; 0 for 0.
   A negative x isn't caught, and the answer then means nothing. */
#include "Mfloat.h"

float t3dFloatSqrt(float x)
{
    float y;

    INV_SQRT(x, y);
    return y * x;
}
