/* 0x1007b1c0 t3dFix16SafeDiv: a / b for 16.16 numbers, rounded toward 0. When b is 0 or the quotient doesn't fit, the largest
   (0x7fffffff) or the smallest value (0x80000001) as the signs say, 0 for 0 / 0, and each time a warning for the debugger. Neither the
   DLL nor eqgame calls it. */
#include "Fix16.h"
#include "Fix16asm.h"

/* For size, not speed: these bytes have no padding after them in the DLL, as only this function and its second copy
   (0x1007b8d0) do. With "t" off it is the same. */
#pragma optimize("s", on)
int t3dFix16SafeDiv(int a, int b)
{
    return fix16SafeDiv(a, b);
}
