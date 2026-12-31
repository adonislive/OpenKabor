/* 0x1007c320 t3dCalculateHeadingPitchRollFromCoefficients: the angles (512 to the circle) of a 3 x 3 rotation, the way back of
   t3dCalculateCoefficientsFromHeadingPitchRoll 0x1007c6c0. They come from the tangent table, each rounded down to a whole number. When
   the turned x axis (row 0) lies along z, roll is 0 and heading has the whole turn. Gives 1, or -1 with three zeros when row 0 is 0. */
#include "Mfloat.h"

float t3dAngleArcTangentFloat(float y, float x, int* exact);      /* 0x1007be70 */

int t3dCalculateHeadingPitchRollFromCoefficients(float m[3][3], float* heading, float* pitch, float* roll)
{
    int result = 1, exact;
    float v[3], length, scale;

    v[0] = m[0][0];
    v[1] = m[0][1];
    v[2] = m[0][2];
    length = v[0] * v[0] + v[1] * v[1];
    INV_SQRT(length, scale);
    length = scale * length;
    if (v[2] == 0.0f && length == 0.0f) {
        *heading = 0.0f;
        *pitch = 0.0f;
        *roll = 0.0f;
        result = -1;
    } else {
        *pitch = t3dAngleArcTangentFloat(v[2], length, &exact);
        if (length == 0.0f) {
            *roll = 0.0f;
            *heading = t3dAngleArcTangentFloat(-m[1][0], m[1][1], &exact);
        } else {
            scale = 1.0f / length;
            *heading = t3dAngleArcTangentFloat(scale * v[1], scale * v[0], &exact);
            *roll = t3dAngleArcTangentFloat(scale * m[1][2], scale * m[2][2], &exact);
        }
    }
    return result;
}
