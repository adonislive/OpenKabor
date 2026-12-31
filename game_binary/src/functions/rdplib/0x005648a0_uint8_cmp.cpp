
// 0x005648a0 uint8_cmp
// Source shape: an int return, a char d overwritten with the result and d |= 0xff keep the explicit MOV / SUB under /Ot,
// the OR AL,0xFF and the MOVSX (the char is sign-extended for the int return).

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x005648a0
int __cdecl uint8_cmp(void* a, void* b)
{
    char x = *(char*)a;
    char y = *(char*)b;
    char d = x - y;
    if (d > 0) {
        d = 1;
    } else if (d < 0) {
        d |= (char)0xff;
    }
    return d;
}
