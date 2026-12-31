/* 0x1007d6c0 t3dRotatePointCCWAboutQuaternion: turns a point by a quaternion of length 1, as t3dQuaternionToMatrix 0x1007d040 does:
   around the z axis, x goes towards y. `to` must not be `point`, which is still read after the first part of `to` is set. */
#include "Quatern.h"
#include "T3dxyz.h"

void t3dRotatePointCCWAboutQuaternion(T3D_XYZ* point, T3D_QUATERNION* q, T3D_XYZ* to)
{
    float a, b, c;

    a = q->w * q->w - (q->x * q->x + q->y * q->y + q->z * q->z);
    b = 2.0f * (point->x * q->x + point->y * q->y + point->z * q->z);
    c = 2.0f * q->w;
    to->x = b * q->x + a * point->x - c * (point->y * q->z - point->z * q->y);
    to->y = a * point->y + b * q->y - c * (point->z * q->x - point->x * q->z);
    to->z = a * point->z + b * q->z - c * (point->x * q->y - point->y * q->x);
}
