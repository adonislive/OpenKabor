#include "rdplib.h"

// 0x1003b960 rdp_decode (the Mac client's name) -- undoes rdp_encode: from the first block to the last
void __cdecl rdp_decode(void* data, int blockCount)
{
    unsigned int* block = (unsigned int*)data;
    while (--blockCount > 0) {
        rdp_cypher(block, (unsigned int*)decode);   // 0x1005aa84
        block[0] ^= block[2];
        block += 2;
        block[-1] ^= block[1];   // after the step: block[1] ^= block[3] before it gives other bytes than the DLL's
    }
    rdp_cypher(block, (unsigned int*)decode);   // 0x1005aa84
}
