#include "rdplib.h"

// 0x1003cf50 bitarray_clearbit (the Mac client's name) -- clears a bit. Returns what it was before
unsigned char __cdecl bitarray_clearbit(bitarray_t* bitarray, unsigned int bit_index)
{
    unsigned char* target = &bitarray->bits[bit_index >> 3];
    unsigned char shift = 7 - (bit_index & 7);
    unsigned char old = (*target >> shift) & 1;
    *target &= ~(1 << shift);
    return old;
}
