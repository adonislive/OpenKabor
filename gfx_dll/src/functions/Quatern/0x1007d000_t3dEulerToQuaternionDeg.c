/* 0x1007d000 t3dEulerToQuaternionDeg: the same as t3dEulerToQuaternion 0x1007cf10 from angles in degrees. The factor is 512 / 360, but
   one step above the nearest float. */
#include "Quatern.h"

void t3dEulerToQuaternionDeg(float pitch, float roll, float heading, T3D_QUATERNION* to)
{
    t3dEulerToQuaternion(pitch * 1.4222224f, roll * 1.4222224f, heading * 1.4222224f, to);
}
