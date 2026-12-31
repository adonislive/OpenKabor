/* 0x1007b120 t3dFix16FromDouble: x as a 16.16 number, rounded toward 0; when it doesn't fit, the largest (0x7fffffff) or the smallest
   value (0x80000001). Neither the DLL nor eqgame calls it. */
#include "Fix16.h"

int t3dFix16FromDouble(double x)
{
    int negative = 0;
    int result;

    if (x > 32767.999985)
        return FIX16_MAX;
    if (x < -32767.999985)
        return FIX16_MIN;
    if (x < 0.0) {
        negative = 1;
        x = -x;
    }
    result = (int)(x * 65536.0);
    if (negative)
        result = -result;
    return result;
}
