// 0x00564680 bitarray_clearbit
// Source shape: the return is read from *p before the read-modify-write of *p. That read cannot move past the store,
// which keeps the return's SHR early and puts the mask in callee-saved EBX.
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00564680
unsigned char __cdecl bitarray_clearbit(bitarray_t* bit_array, unsigned int bit_index)
{
    unsigned char *p = &bit_array->bits[bit_index >> 3];
    unsigned char shift = 7 - (bit_index & 7);
    unsigned char old = (*p >> shift) & 1;
    *p &= ~(1 << shift);
    return old;
}
#pragma optimize("", on)
