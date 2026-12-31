/* 0x1007d420 t3dVectorAngleToQuaternion: the turn by an angle (512 to the circle) around the axis x, y, z, which must have length 1, as
   a quaternion. */
#include "Quatern.h"

void t3dVectorAngleToQuaternion(float x, float y, float z, float angle, T3D_QUATERNION* to)
{
    float s;

    angle = angle * 0.5f;
    s = t3dFloatSine(angle);
    to->w = t3dFloatCosine(angle);
    to->x = x * s;
    to->y = y * s;
    to->z = z * s;
}
