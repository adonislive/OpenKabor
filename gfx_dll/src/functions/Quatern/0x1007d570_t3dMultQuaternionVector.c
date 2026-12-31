/* 0x1007d570 t3dMultQuaternionVector: to = q * v, with the three numbers v as a quaternion whose w is 0. `to` must not be `q`, which is
   still read after its first part is set. */
#include "Quatern.h"

void t3dMultQuaternionVector(T3D_QUATERNION* q, float* v, T3D_QUATERNION* to)
{
    to->w = -q->x * v[0] - q->y * v[1] - q->z * v[2];
    to->x = q->w * v[0] + (q->y * v[2] - q->z * v[1]);
    to->y = q->w * v[1] + (q->z * v[0] - q->x * v[2]);
    to->z = q->w * v[2] + (q->x * v[1] - q->y * v[0]);
}
