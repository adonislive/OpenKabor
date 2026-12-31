
// 0x00556124 UTF8_isdigit (Mac, PPC)
#include <ctype.h>  // iswdigit (the real C runtime header)
int __cdecl UTF8_convertCharToUTF16(char* utf8, unsigned short* utf16);   // definer's C++ declaration; 0x00555e08

#pragma optimize("y", off)
extern "C" int __cdecl UTF8_isdigit(char* str, int* charSize)   // 0x00556124
{
    int result = UTF8_convertCharToUTF16(str, (unsigned short*)&str);   // 0x00555e08
    if (charSize) {
        *charSize = result;
    }
    return iswdigit((int)str);  // 0x005ca2c3
}
