/* 0x1007b1a0 t3dFix16Mult: a * b for 16.16 numbers, rounded down. A product that doesn't fit isn't noticed: its top bits are lost.
   Neither the DLL nor eqgame calls it. */
#include "Fix16.h"
#include "Fix16asm.h"

int t3dFix16Mult(int a, int b)
{
    return fix16Mult(a, b);
}
