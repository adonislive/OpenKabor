/* 0x1007d5e0 t3dConjugateQuaternion: copies a quaternion to `to` with the signs of x, y and z changed: for one of length 1, the same
   turn the other way. `to` may be `q`. */
#include "Quatern.h"

void t3dConjugateQuaternion(T3D_QUATERNION* q, T3D_QUATERNION* to)
{
    to->w = q->w;
    to->x = -q->x;
    to->y = -q->y;
    to->z = -q->z;
}
