#include "rdplib.h"   // rdplib declarations (real names, one header)
// Source shape: pragma optimize("t", on); the /Ot weight model may suppress the 0x3f cache
#pragma optimize("t", on)


// 0x00562dd0
void __cdecl rdp_cypher(unsigned int* blockData, unsigned int* keyData)
{
    unsigned int L = blockData[0];
    unsigned int R = blockData[1];
    int rounds = 2;
    do {
        unsigned int t = (R << 0x1c | R >> 4) ^ *keyData++;
        unsigned int acc =
              SP1[t >> 0x18 & 0x3f]
            | SP3[t >> 0x10 & 0x3f]
            | SP5[t >> 0x08 & 0x3f]
            | SP7[t & 0x3f];
        t = *keyData++ ^ R;
        L = L ^ (
              SP2[t >> 0x18 & 0x3f]
            | SP4[t >> 0x10 & 0x3f]
            | SP6[t >> 0x08 & 0x3f]
            | SP8[t & 0x3f]
            | acc);
        t = (L << 0x1c | L >> 4) ^ *keyData++;
        acc =
              SP1[t >> 0x18 & 0x3f]
            | SP3[t >> 0x10 & 0x3f]
            | SP5[t >> 0x08 & 0x3f]
            | SP7[t & 0x3f];
        t = *keyData++ ^ L;
        R = R ^ (
              SP2[t >> 0x18 & 0x3f]
            | SP4[t >> 0x10 & 0x3f]
            | SP6[t >> 0x08 & 0x3f]
            | SP8[t & 0x3f]
            | acc);
        rounds = rounds - 1;
    } while (rounds != 0);
    blockData[0] = R;
    blockData[1] = L;
}
