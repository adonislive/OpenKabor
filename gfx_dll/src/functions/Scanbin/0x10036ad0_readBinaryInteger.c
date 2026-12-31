/* 0x10036ad0 readBinaryInteger (our name; readBinaryToken here before): a whole number in size bytes, its sign carried into the rest;
   0, or 1 when the file ends before that. */
#include "T3dparse.h"

__inline int __cdecl readBinaryInteger(T3D_SCANCONTEXT* scan, int* to, unsigned int size)   /* 0x10036ad0 */
{
    union { char bytes[4]; int value; } u;
    unsigned char fill;

    if (readBytes(scan, u.bytes, size))
        return 1;
    fill = u.bytes[size - 1] < 0 ? 0xFF : 0;
    for (; size < sizeof(u.bytes); size++)
        u.bytes[size] = (char)fill;
    *to = u.value;
    return 0;
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) int (__cdecl* g_writeOut_readBinaryInteger)(T3D_SCANCONTEXT*, int*, unsigned int) = readBinaryInteger;
