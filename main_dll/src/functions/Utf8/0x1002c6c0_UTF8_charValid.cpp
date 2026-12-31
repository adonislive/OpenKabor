#include "Utf8.h"

// 0x1002c6c0 UTF8_charValid (the PPC client's name) -- how many bytes a UTF-8 character has; 0 when the bytes are not a valid character
int __cdecl UTF8_charValid(const unsigned char *text)
{
    int length = UTF8_charSize(text);
    if (length == 0)
        return 0;
    if (length != 1) {
        if ((*text & 0xc0) != 0xc0)
            return 0;
        if ((*text & (1 << (7 - length))) != 0)
            return 0;
        for (int i = 1; i < length; i++) {
            if ((text[i] & 0xc0) != 0x80)
                return 0;
        }
    }
    return length;
}
