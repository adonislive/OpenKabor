/* 0x1007d3d0 t3dQuaternionToEulerDeg: the same as t3dQuaternionToEuler 0x1007d2e0 in degrees. */
#include "Quatern.h"

void t3dQuaternionToEulerDeg(T3D_QUATERNION* q, float* pitch, float* roll, float* heading)
{
    float p, r, h;

    t3dQuaternionToEuler(q, &p, &r, &h);
    *pitch = p * (360.0f / 512.0f);
    *roll = r * (360.0f / 512.0f);
    *heading = h * (360.0f / 512.0f);
}
