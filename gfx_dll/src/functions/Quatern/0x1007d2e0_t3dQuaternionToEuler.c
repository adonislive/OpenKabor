/* 0x1007d2e0 t3dQuaternionToEuler: the three angles (0 to 512, the whole circle) of a quaternion of length 1, through its 3x3 rotation:
   those that t3dEulerToQuaternion 0x1007cf10 makes the same turn of. They need not be the ones it was made of. Pitch is never between
   128 and 384. */
#include "Quatern.h"

void t3dQuaternionToEuler(T3D_QUATERNION* q, float* pitch, float* roll, float* heading)
{
    float m[3][3];

    m[0][0] = q->w * q->w + q->x * q->x - q->y * q->y - q->z * q->z;
    m[0][1] = 2.0f * (q->x * q->y + q->w * q->z);
    m[0][2] = 2.0f * (q->x * q->z - q->w * q->y);
    m[1][0] = 2.0f * (q->x * q->y - q->w * q->z);
    m[1][1] = q->w * q->w - q->x * q->x + q->y * q->y - q->z * q->z;
    m[1][2] = 2.0f * (q->w * q->x + q->y * q->z);
    m[2][0] = 2.0f * (q->w * q->y + q->x * q->z);
    m[2][1] = 2.0f * (q->y * q->z - q->w * q->x);
    m[2][2] = q->w * q->w - q->x * q->x - q->y * q->y + q->z * q->z;
    t3dCalculateAccurateHeadingPitchRollFromCoefficients(m, heading, pitch, roll);
}
