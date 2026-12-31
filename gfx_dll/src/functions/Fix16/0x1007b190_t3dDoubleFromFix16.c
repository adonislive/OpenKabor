/* 0x1007b190 t3dDoubleFromFix16: a 16.16 number as a double, without loss. Neither the DLL nor eqgame calls it. */
#include "Fix16.h"

double t3dDoubleFromFix16(int x)
{
    return x * (1.0 / 65536.0);
}
