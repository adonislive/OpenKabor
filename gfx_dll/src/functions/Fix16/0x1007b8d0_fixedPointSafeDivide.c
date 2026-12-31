/* 0x1007b8d0 fixedPointSafeDivide (our name): the same as t3dFix16SafeDiv 0x1007b1c0, a second copy of its code;
   t3dAngleArcTangentFix16 0x1007b430 uses it. */
#include "Fix16.h"
#include "Fix16asm.h"

/* For size, not speed: these bytes have no padding after them in the DLL, as only this function and its second copy
   (0x1007b1c0) do. With "t" off it is the same. */
#pragma optimize("s", on)
__inline int fixedPointSafeDivide(int a, int b)
{
    return fix16SafeDiv(a, b);
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) int (*g_writeOut_fixedPointSafeDivide)(int, int) = fixedPointSafeDivide;
