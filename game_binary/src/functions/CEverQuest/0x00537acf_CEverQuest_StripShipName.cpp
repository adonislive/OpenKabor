
// 0x00537acf CEverQuest::StripShipName
#include <string.h>  // memcpy (the real C runtime header)
#include <ctype.h>  // iswdigit (the real C runtime header)
int __cdecl UTF8_convertCharToUTF16(char* utf8, unsigned short* utf16);   // definer's C++ declaration; 0x00555e08


#pragma optimize("y", off)
#include "CEverQuest.h"
char* CEverQuest::StripShipName(char* src, char* dest)   // 0x00537acf
{
    char* s = src;
    char* d = dest;
    short ch;
    if (*s) {
        do {
            int w = UTF8_convertCharToUTF16(s, (unsigned short*)&ch);   // 0x00555e08
            if (!iswdigit(ch) && ch != 0x23) {  // 0x005ca2c3
                memcpy(d, s, w);  // 0x005c6c50
                d += w;
            }
            s += w;
        } while (*s);
    }
    *d = 0;
    return dest;
}
#pragma optimize("y", on)
