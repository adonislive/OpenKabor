#include "rdplib.h"

// 0x1003ce50 bitarray_copy (the Mac client's name) -- copies byteCount bytes of bits, from bit bitOffset on, to dest; past the array's end they are
// 0. With the array itself as dest it moves the bits down
void __cdecl bitarray_copy(bitarray_t* bitarray, unsigned char* dest, unsigned int bitOffset, unsigned int byteCount)
{
    char* sourcePtr = (char*)&bitarray->bits[bitOffset >> 3];
    unsigned int max = (0x400 - bitOffset) >> 3;
    unsigned char bitShift = bitOffset & 7;
    if (max > byteCount) {
        max = byteCount;
    }
    byteCount = byteCount - max;
    while (max--) {
        *dest = (unsigned char)((*sourcePtr << bitShift) | ((unsigned char)sourcePtr[1] >> (8 - bitShift)));
        dest++;
        sourcePtr++;
    }
    if (byteCount != 0) {
        byteCount--;
        *dest = (unsigned char)(*sourcePtr << bitShift);
        dest++;
    }
    while (byteCount--) {
        *dest++ = 0;
    }
}
