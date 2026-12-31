
// 0x00564870 uint16_cmp
// Source shape: as uint8_cmp 0x005648a0, an int return, a short d overwritten with the result and d |= 0xffff give the
// original's MOV EAX,1 / MOVSX EAX,AX (d > 0), JGE, OR EAX,-1 / MOVSX EAX,AX (d <= 0).

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00564870
int __cdecl uint16_cmp(void* a, void* b)
{
    short x = *(short*)a;
    short y = *(short*)b;
    short d = x - y;
    if (d > 0) {
        d = 1;
    } else if (d < 0) {
        d |= (short)0xffff;
    }
    return d;
}
