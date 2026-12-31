#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00564560 bitarray_clear
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
// 0x00564560
void __cdecl bitarray_clear(bitarray_t* bufferPtr) {
    bitarray_t* b = bufferPtr;
    memset(b->bits, 0, sizeof(b->bits));
    b->high_byte = 0;
}
