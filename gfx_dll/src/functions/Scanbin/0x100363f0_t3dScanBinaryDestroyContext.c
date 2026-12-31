/* 0x100363f0 _t3dScanBinaryDestroyContext: frees a scanner. _t3dParseDestroyContext and _t3dScanAsciiDestroyContext have the same
   code and the linker kept one; it stands among the functions of Scanbin. */
#include "T3dparse.h"

void __cdecl _t3dScanBinaryDestroyContext(T3D_SCANCONTEXT* scan)   /* 0x100363f0 */
{
    t3dFreeMemory(scan);
}
