/* 0x100363f0 _t3dScanAsciiDestroyContext: frees a scanner.
   _t3dParseDestroyContext and _t3dScanBinaryDestroyContext have the same code; the linker kept one copy. */
#include "T3dparse.h"

void __cdecl _t3dScanAsciiDestroyContext(T3D_SCANCONTEXT* scan)   /* 0x100363f0 */
{
    t3dFreeMemory(scan);
}
