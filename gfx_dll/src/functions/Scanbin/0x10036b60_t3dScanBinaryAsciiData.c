/* 0x10036b60 _t3dScanBinaryAsciiData: a string, after its length in size bytes (1 or 2), with the 8-byte key taken off it; 0, or 1 after
   an error. The 1 for no memory, without a message, never comes: t3dAllocateMemory 0x10081140 ends the program instead. */
#include "T3dparse.h"

extern const unsigned char _t3dWldFileStringMask[8];   /* 0x100c7418: the key */

__inline int __cdecl _t3dScanBinaryAsciiData(T3D_SCANCONTEXT* scan, char** to, int size)   /* 0x10036b60 */
{
    unsigned char bytes[4];
    int key = 0;
    int length;
    char* at;

    if (readBytes(scan, bytes, size))
        return 1;
    length = bytes[0];
    if (size > 1)
        length = (length << 8) + bytes[1];
    *to = (char*)t3dAllocateMemory(length + 1);
    if (!*to)
        return 1;
    if (readBytes(scan, *to, length))
        return 1;
    at = *to;
    while (length--) {
        *at++ ^= _t3dWldFileStringMask[key++];   /* 0x100c7418 */
        key &= 7;
    }
    *at = 0;
    return 0;
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) int (__cdecl* g_writeOut_t3dScanBinaryAsciiData)(T3D_SCANCONTEXT*, char**, int) = _t3dScanBinaryAsciiData;
