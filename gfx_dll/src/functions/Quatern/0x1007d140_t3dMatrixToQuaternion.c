/* 0x1007d140 t3dMatrixToQuaternion: the quaternion of a 3x3 rotation (t3dQuaternionToMatrix 0x1007d040), worked out from the largest of
   its four parts. When that is not w, as for a turn of more than 120 degrees or, depending on the axis, already of more than 90, w comes
   out wrong: it is a sum where it should be a difference: the DLL's own mistake. The DLL itself doesn't call this function. */
#include "Quatern.h"

void t3dMatrixToQuaternion(float m[3][3], T3D_QUATERNION* to)
{
    float trace[4], part, scale;
    int i = 0;

    trace[0] = m[0][0] + m[1][1] + m[2][2];
    trace[1] = m[0][0] - m[1][1] - m[2][2];
    trace[2] = m[1][1] - m[0][0] - m[2][2];
    trace[3] = m[2][2] - (m[0][0] + m[1][1]);
    if (trace[1] > trace[0])
        i = 1;
    if (trace[2] > trace[i])
        i = 2;
    if (trace[3] > trace[i])
        i = 3;
    part = t3dFloatSqrt(trace[i] + 1.0f) * 0.5f;
    scale = 1.0f / (part * 4.0f);
    switch (i) {
    case 0:
        to->w = part;
        to->x = (m[1][2] - m[2][1]) * scale;
        to->y = (m[2][0] - m[0][2]) * scale;
        to->z = (m[0][1] - m[1][0]) * scale;
        break;
    case 1:
        to->x = part;
        to->y = (m[0][1] + m[1][0]) * scale;
        to->z = (m[0][2] + m[2][0]) * scale;
        to->w = (m[1][2] + m[2][1]) * scale;
        break;
    case 2:
        to->y = part;
        to->x = (m[0][1] + m[1][0]) * scale;
        to->z = (m[1][2] + m[2][1]) * scale;
        to->w = (m[0][2] + m[2][0]) * scale;
        break;
    case 3:
        to->z = part;
        to->x = (m[0][2] + m[2][0]) * scale;
        to->y = (m[1][2] + m[2][1]) * scale;
        to->w = (m[0][1] + m[1][0]) * scale;
        break;
    }
}
