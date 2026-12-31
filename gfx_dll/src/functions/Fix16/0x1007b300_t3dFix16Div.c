/* 0x1007b300 t3dFix16Div: a / b for 16.16 numbers, rounded toward 0, without any check: the processor raises an exception when b is 0 or
   the quotient doesn't fit. Neither the DLL nor eqgame calls it. */
#include "Fix16.h"
#include "Fix16asm.h"

int t3dFix16Div(int a, int b)
{
    return fix16Div(a, b);
}
