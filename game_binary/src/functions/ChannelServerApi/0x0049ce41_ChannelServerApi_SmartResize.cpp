
// 0x0049ce41 ChannelServerApi_SmartResize
// PPC (SmartResize__16ChannelServerApiFPvii) and MMOBUGS's list (EQClasses.cpp:3074, __cdecl) have it as a static member
// of ChannelServerApi; Mac's strings have no name for it. Ours was the C function reallocateAlignedMemory. It resizes a
// block that keeps its size 8 bytes before it, rounded up to the alignment; size 0 frees it.


#include <stdlib.h>  // free, realloc, malloc (the real C runtime header)
#include "ChannelServerApi.h"
void* __cdecl ChannelServerApi::SmartResize(void* buf, int requestedSize, int alignmentSize)   // 0x0049ce41
{
    int alignedSize = ((requestedSize + alignmentSize - 1) / alignmentSize) * alignmentSize;

    if (alignedSize == 0) {
        if (buf)
            free((char*)buf - 8);  // 0x005c7bed
        return 0;
    }

    char* newBuf;
    if (!buf) {
        newBuf = (char*)malloc(alignedSize + 8);  // 0x005c8414
    } else {
        if (alignedSize == *(int*)((char*)buf - 8))
            return buf;
        newBuf = (char*)realloc((char*)buf - 8, alignedSize + 8);  // 0x005c80e5
        if (!newBuf)
            return 0;
    }

    *(int*)newBuf = alignedSize;
    return newBuf + 8;
}
