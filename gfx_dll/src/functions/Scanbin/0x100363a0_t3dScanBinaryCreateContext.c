/* 0x100363a0 _t3dScanBinaryCreateContext: a scanner of a file whose tokens are written as bytes. The NULL for no memory never comes:
   t3dAllocateMemory 0x10081140 ends the program instead. */
#include "T3dparse.h"

T3D_SCANCONTEXT* __cdecl _t3dScanBinaryCreateContext(T3D_PARSECONTEXT* parser, ParseFile* file)   /* 0x100363a0 */
{
    T3D_SCANCONTEXT* scan = (T3D_SCANCONTEXT*)t3dAllocateMemory(sizeof(T3D_SCANCONTEXT));

    if (!scan) {
        _t3dParseError(parser, "out of memory");
        return NULL;
    }
    scan->getToken = _t3dScanBinaryGetToken;
    scan->destroy = _t3dScanBinaryDestroyContext;
    scan->file = file;
    scan->line = 0;
    scan->parser = parser;
    return scan;
}
