// rdp_cypher 0x00562dd0 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern char g_0x006275b0[];   // encode, rdp-main2's name: the key rdp_cypher encrypts with (rdplib_data.cpp). Label: it keeps its address name, see rdplib.h's globals block
#pragma optimize("t", on)
// 0x00562f40
void __cdecl rdp_encode(void* data, int count)
{
    count--;
    unsigned int* p = (unsigned int*)data + count * 2;
    rdp_cypher(p, (unsigned int*)g_0x006275b0);
    if (count > 0) {
        do {
            p -= 2;
            p[0] ^= p[2];
            unsigned int* q = &p[1];
            *q ^= q[2];
            rdp_cypher(p, (unsigned int*)g_0x006275b0);
        } while (--count);
    }
}
#pragma optimize("", on)
