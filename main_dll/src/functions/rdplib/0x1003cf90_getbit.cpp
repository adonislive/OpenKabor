#include "rdplib.h"

// 0x1003cf90 getbit (the Mac client's name) -- a bit; bit 0 is the first byte's highest
unsigned char __cdecl getbit(unsigned char* bits, unsigned int bit_index)
{
    unsigned char byte = bits[bit_index >> 3];
    byte >>= (7 - (bit_index & 7));
    byte &= 1;
    return byte;
}
