/* 0x10036c60 readCountedData (our name; readTokenData here before): a block of bytes, after its length; 0, or 1 when the file ends before
   that. It always reads four bytes for the length and uses the first, or the first two when size is more than 1. */
#include "T3dparse.h"

__inline int __cdecl readCountedData(T3D_SCANCONTEXT* scan, void** to, int size)   /* 0x10036c60 */
{
    unsigned char bytes[4];
    int length;

    if (readBytes(scan, bytes, 4))
        return 1;
    length = bytes[0];
    if (size > 1)
        length = (length << 8) + bytes[1];
    *to = t3dAllocateMemory(length);
    if (!*to)
        return 1;
    if (readBytes(scan, *to, length))
        return 1;
    return 0;
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) int (__cdecl* g_writeOut_readCountedData)(T3D_SCANCONTEXT*, void**, int) = readCountedData;
