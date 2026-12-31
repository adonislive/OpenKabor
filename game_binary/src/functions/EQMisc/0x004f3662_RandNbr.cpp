#include "EQMisc.h"   // g_RandIndex1
// 0x004f3662 RandNbr - exp7: x reused (i->result, EAX via a1); j LOCAL (->EDX survivor);
//   pi->ECX; index=x forced to callee-saved ESI -> push esi + mov esi,eax copy.

// 0x004f3662
int RandNbr()
{
    int x = g_RandIndex1;
    int j = g_RandIndex2;
    int* pi = &g_RandTable[x];
    int index = x;
    x = (g_RandTable[j] + *pi) & 0x3fffffff;
    *pi = x;
    if (++index == 0x37) index = 0;
    if (++j == 0x37) j = 0;
    g_RandIndex1 = index;
    g_RandIndex2 = j;
    return x >> 6;
}
