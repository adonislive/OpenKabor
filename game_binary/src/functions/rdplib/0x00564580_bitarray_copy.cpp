// 0x00564580 bitarray_copy
// Source shape: max itself is the loop counter (no separate count).

#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void * __cdecl memset(void *, int, unsigned int);

#pragma intrinsic(memset)
#pragma optimize("t", on)

// 0x00564580
void __cdecl bitarray_copy(bitarray_t* bitfieldSource, unsigned char *destBuffer, unsigned int bitOffset, unsigned int byteCount)
{
    char *sourcePtr = (char *)&bitfieldSource->bits[bitOffset >> 3];
    unsigned int max = (0x1000 - bitOffset) >> 3;
    unsigned char bitShift = (unsigned char)bitOffset & 7;
    if (max > byteCount) {
        max = byteCount;
    }
    byteCount = byteCount - max;
    while (max--) {
        *destBuffer = (unsigned char)((*sourcePtr << bitShift) | ((unsigned char)sourcePtr[1] >> (8 - bitShift)));
        destBuffer++;
        sourcePtr++;
    }
    if (byteCount != 0) {
        byteCount--;
        *destBuffer = (unsigned char)(*sourcePtr << bitShift);
        destBuffer++;
    }
    while (byteCount--) {
        *destBuffer++ = 0;
    }
}
