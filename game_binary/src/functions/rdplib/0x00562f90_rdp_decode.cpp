
// 0x00562f90 rdp_decode
// rdp_cypher 0x00562dd0 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
extern char g_0x0062758c[];   // decode, rdp-main2's name: the key rdp_cypher decrypts with (rdplib_data.cpp). Label: it keeps its address name, see rdplib.h's globals block
#pragma optimize("t", on)
// 0x00562f90
void __cdecl rdp_decode(void* data, int blockCount)
{
    unsigned int* dataBlocks = (unsigned int*)data;
    blockCount--;
    if (blockCount > 0) {
        do {
            rdp_cypher(dataBlocks, (unsigned int*)g_0x0062758c);
            *dataBlocks ^= dataBlocks[2];
            dataBlocks += 2;
            dataBlocks[-1] ^= dataBlocks[1];
            --blockCount;
        } while (blockCount != 0);
    }
    rdp_cypher(dataBlocks, (unsigned int*)g_0x0062758c);
}
#pragma optimize("", on)
