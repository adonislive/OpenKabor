/* 0x1007c7d0 t3dCalculateAccurateCoefficientsFromHeadingPitchRoll: m = the 3 x 3 rotation of three angles (512 to the circle), with sines
   and cosines taken between two table entries. Its rows are the turned x, y and z axes: x' = x * m[0][0] + y * m[1][0] + z * m[2][0], and
   y' and z' the same way with the second and third column. A point turns first by roll (y toward z), then by pitch (x toward z), then by
   heading (x toward y). Gives 1. */
#include "Mfloat.h"

int t3dCalculateAccurateCoefficientsFromHeadingPitchRoll(float heading, float pitch, float roll, float m[3][3])
{
    float sh = interpolatedSine(heading), ch = interpolatedCosine(heading);
    float sp = -interpolatedSine(pitch), cp = interpolatedCosine(pitch);
    float sr = interpolatedSine(roll), cr = interpolatedCosine(roll);
    float srsp = sr * sp, crsp = cr * sp;

    m[0][0] = cp * ch;
    m[0][1] = cp * sh;
    m[0][2] = -sp;
    m[1][0] = srsp * ch - cr * sh;
    m[1][1] = cr * ch + srsp * sh;
    m[1][2] = sr * cp;
    m[2][0] = crsp * ch + sr * sh;
    m[2][1] = crsp * sh - sr * ch;
    m[2][2] = cr * cp;
    return 1;
}
