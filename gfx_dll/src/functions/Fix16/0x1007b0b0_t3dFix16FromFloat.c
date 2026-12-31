/* 0x1007b0b0 t3dFix16FromFloat: x as a 16.16 number, rounded toward 0; when it doesn't fit, the largest (0x7fffffff) or the smallest
   value (0x80000001). The DLL's own mistake: 32768 itself, the first number that is too large, gets through the test and comes out as
   -32768. Neither the DLL nor eqgame calls it. */
#include "Fix16.h"

int t3dFix16FromFloat(float x)
{
    int negative = 0;
    int result;

    if (x > 32768.0f)
        return FIX16_MAX;
    if (x < -32768.0f)
        return FIX16_MIN;
    if (x < 0.0f) {
        x = -x;
        negative = 1;
    }
    result = (int)(x * 65536.0f);
    if (negative)
        result = -result;
    return result;
}
