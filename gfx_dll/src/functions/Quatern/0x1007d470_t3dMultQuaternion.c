/* 0x1007d470 t3dMultQuaternion: to = a * b: the turn b and then the turn a. `to` must be neither `a` nor `b`, which are still read after
   its first part is set. */
#include "Quatern.h"

void t3dMultQuaternion(T3D_QUATERNION* a, T3D_QUATERNION* b, T3D_QUATERNION* to)
{
    to->w = a->w * b->w - a->x * b->x - a->y * b->y - a->z * b->z;
    to->x = a->w * b->x + b->w * a->x + (a->y * b->z - a->z * b->y);
    to->y = a->w * b->y + b->w * a->y + (a->z * b->x - a->x * b->z);
    to->z = a->w * b->z + b->w * a->z + (a->x * b->y - a->y * b->x);
}
