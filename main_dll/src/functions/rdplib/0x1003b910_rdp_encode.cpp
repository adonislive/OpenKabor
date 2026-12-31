#include "rdplib.h"

// 0x1003b910 rdp_encode (the Mac client's name) -- encrypts blockCount blocks of 8 bytes in place, from the last to the first; each is mixed with the
// one after it first
void __cdecl rdp_encode(void* data, int blockCount)
{
    blockCount--;
    unsigned int* block = (unsigned int*)data + blockCount * 2;
    rdp_cypher(block, (unsigned int*)encode);   // 0x1005aaa8
    for (; blockCount > 0; blockCount--) {
        block -= 2;
        block[0] ^= block[2];
        unsigned int* second = &block[1];   // block[1] ^= block[3] gives other bytes than the DLL's
        *second ^= second[2];
        rdp_cypher(block, (unsigned int*)encode);   // 0x1005aaa8
    }
}
