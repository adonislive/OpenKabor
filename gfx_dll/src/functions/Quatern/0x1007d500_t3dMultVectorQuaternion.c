/* 0x1007d500 t3dMultVectorQuaternion: to = v * q, with the three numbers v as a quaternion whose w is 0. `to` must not be `q`, which is
   still read after its first part is set. */
#include "Quatern.h"

void t3dMultVectorQuaternion(float* v, T3D_QUATERNION* q, T3D_QUATERNION* to)
{
    to->w = -v[0] * q->x - v[1] * q->y - v[2] * q->z;
    to->x = q->w * v[0] + (v[1] * q->z - v[2] * q->y);
    to->y = q->w * v[1] + (v[2] * q->x - v[0] * q->z);
    to->z = q->w * v[2] + (v[0] * q->y - v[1] * q->x);
}
