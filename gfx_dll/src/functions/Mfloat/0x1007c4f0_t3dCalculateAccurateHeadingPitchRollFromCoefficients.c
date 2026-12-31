/* 0x1007c4f0 t3dCalculateAccurateHeadingPitchRollFromCoefficients: the angles (0 to 512, 512 to the circle) of a 3 x 3 rotation, the way
   back of t3dCalculateAccurateCoefficientsFromHeadingPitchRoll 0x1007c7d0. They aren't rounded. When the turned x axis (row 0) lies along
   z, roll is 0 and heading has the whole turn. Gives 1, or -1 with three zeros when row 0 is 0. */
#include <math.h>
#include "Mfloat.h"

#define TO_512 (256.0f / 3.14159265358979f)

int t3dCalculateAccurateHeadingPitchRollFromCoefficients(float m[3][3], float* heading, float* pitch, float* roll)
{
    int result = 1;
    float x = m[0][0], y = m[0][1], z = m[0][2];
    float length = x * x + y * y, scale;

    INV_SQRT(length, scale);
    length = scale * length;
    if (z == 0.0f && length == 0.0f) {
        *heading = 0.0f;
        *pitch = 0.0f;
        *roll = 0.0f;
        result = -1;
    } else {
        *pitch = (float)atan2(z, length) * TO_512;
        if (length == 0.0f) {
            *roll = 0.0f;
            *heading = (float)atan2(-m[1][0], m[1][1]) * TO_512;
        } else {
            scale = 1.0f / length;
            *heading = (float)atan2(scale * y, scale * x) * TO_512;
            *roll = (float)atan2(scale * m[1][2], scale * m[2][2]) * TO_512;
        }
        if (*heading < 0.0f)
            *heading += 512.0f;
        if (*pitch < 0.0f)
            *pitch += 512.0f;
        if (*roll < 0.0f)
            *roll += 512.0f;
    }
    return result;
}
