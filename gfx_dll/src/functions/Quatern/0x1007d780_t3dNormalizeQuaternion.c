/* 0x1007d780 t3dNormalizeQuaternion: brings a quaternion to length 1. With all four parts 0 it divides by 0. */
#include "Quatern.h"

void t3dNormalizeQuaternion(T3D_QUATERNION* q)
{
    float scale = 1.0f / t3dFloatSqrt(q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z);

    q->w = q->w * scale;
    q->x = q->x * scale;
    q->y = q->y * scale;
    q->z = q->z * scale;
}
