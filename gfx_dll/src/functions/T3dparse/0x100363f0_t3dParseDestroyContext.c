/* 0x100363f0 _t3dParseDestroyContext: frees a parser.
   _t3dScanBinaryDestroyContext has the same code; the linker kept one copy. */
#include "T3dparse.h"

void __cdecl _t3dParseDestroyContext(T3D_PARSECONTEXT* parser)   /* 0x100363f0 */
{
    t3dFreeMemory(parser);
}
