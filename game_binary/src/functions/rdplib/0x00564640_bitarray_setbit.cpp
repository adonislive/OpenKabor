// 0x00564640 bitarray_setbit
// The same form as bitarray_clearbit 0x00564680: the same read before the write; the read-modify-write is OR (set),
// not AND-NOT (clear).
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00564640
unsigned char __cdecl bitarray_setbit(bitarray_t* bit_array, unsigned int bit_index)
{
    unsigned char *p = &bit_array->bits[bit_index >> 3];
    unsigned char shift = 7 - (bit_index & 7);
    unsigned char old = (*p >> shift) & 1;
    *p |= (1 << shift);
    return old;
}
#pragma optimize("", on)
