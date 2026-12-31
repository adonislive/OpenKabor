/* 0x10036d30 readBinaryDataWithErrorHandling: reads size bytes from the scanner's file; 0 when all were there, else a message
   and 1. The name is ours. */
#include "T3dparse.h"

__inline int __cdecl readBinaryDataWithErrorHandling(T3D_SCANCONTEXT* scan, void* to, int size)   /* 0x10036d30 */
{
    int count = _t3dParseFileRead(scan->file, to, size);

    if (count == size)
        return 0;
    _t3dParseError(scan->parser, count == 0 ? "binary scanner: incomplete token in WLD file" : "binary scanner: read error");
    return 1;
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) int (__cdecl* g_writeOut_readBinaryDataWithErrorHandling)(T3D_SCANCONTEXT*, void*, int) = readBinaryDataWithErrorHandling;
