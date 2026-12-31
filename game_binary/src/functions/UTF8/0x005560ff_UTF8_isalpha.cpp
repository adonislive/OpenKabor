
// 0x005560ff UTF8_isalpha (Mac, PPC; our earlier name convertUTF8CharToUTF16AndStore): iswalpha of the character, its size through the pointer; the pair of UTF8_isdigit 0x00556124
#include <ctype.h>  // iswalpha (the real C runtime header)
#pragma optimize("y", off)
int __cdecl UTF8_convertCharToUTF16(char* utf8, unsigned short* utf16);   // definer's C++ declaration; 0x00555e08

int __cdecl UTF8_isalpha(char* str, int* charSize)   // 0x005560ff
{
    int ret = UTF8_convertCharToUTF16(str, (unsigned short*)(&str));   // 0x00555e08
    if (charSize)
        *charSize = ret;
    return iswalpha((int)str);  // 0x005ca2b2
}
