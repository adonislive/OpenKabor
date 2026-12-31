/* 0x1007d040 t3dQuaternionToMatrix: the 3x3 rotation of a quaternion of length 1. It turns a point by x' = x*m[0][0] + y*m[1][0] +
   z*m[2][0] and so on, so each m[i] is one of the three axes after the turn. */
#include "Quatern.h"

void t3dQuaternionToMatrix(T3D_QUATERNION* q, float m[3][3])
{
    m[0][0] = q->w * q->w + q->x * q->x - q->y * q->y - q->z * q->z;
    m[0][1] = 2.0f * (q->x * q->y + q->w * q->z);
    m[0][2] = 2.0f * (q->x * q->z - q->w * q->y);
    m[1][0] = 2.0f * (q->x * q->y - q->w * q->z);
    m[1][1] = q->w * q->w - q->x * q->x + q->y * q->y - q->z * q->z;
    m[1][2] = 2.0f * (q->w * q->x + q->y * q->z);
    m[2][0] = 2.0f * (q->w * q->y + q->x * q->z);
    m[2][1] = 2.0f * (q->y * q->z - q->w * q->x);
    m[2][2] = q->w * q->w - q->x * q->x - q->y * q->y + q->z * q->z;
}
