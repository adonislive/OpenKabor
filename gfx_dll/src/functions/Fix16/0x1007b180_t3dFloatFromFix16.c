/* 0x1007b180 t3dFloatFromFix16: a 16.16 number as a float, which has room for 24 bits: a number of 256 or more can lose its lowest ones.
   Neither the DLL nor eqgame calls it. */
#include "Fix16.h"

float t3dFloatFromFix16(int x)
{
    return x * (1.0f / 65536.0f);
}
