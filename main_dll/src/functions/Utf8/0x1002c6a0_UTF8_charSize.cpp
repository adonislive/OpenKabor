#include "Utf8.h"

// 0x1002c6a0 UTF8_charSize (the Mac client's name) -- how many bytes a UTF-8 character has, by its first byte
int __cdecl UTF8_charSize(const unsigned char *text)
{
    if ((*text & 0x80) == 0)
        return 1;
    return UTF8_charSizeArray[(*text >> 2) & 0xf];   // 0x10059088
}
