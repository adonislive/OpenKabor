
// 0x005646c0 getbit

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x005646c0
unsigned char getbit(unsigned char* bits, unsigned int bitnum)
{
    unsigned char byte = bits[bitnum >> 3];
    byte >>= (7 - (bitnum & 7));
    byte &= 1;
    return byte;
}
#pragma optimize("", on)
