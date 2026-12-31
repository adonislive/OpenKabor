/* 0x1007c2a0 t3dFloatInvSqrt_C: 1 / square root (INV_SQRT in Mfloat.h), about as exact as a float can be; for 0 it is about 2.9e19, not
   infinity. A negative x isn't caught, and the answer then means nothing. s3dSetJumpTable 0x1007a3d0 sets t3dFloatInvSqrt to it. */
#include "Mfloat.h"

float t3dFloatInvSqrt_C(float x)
{
    float y;

    INV_SQRT(x, y);
    return y;
}
