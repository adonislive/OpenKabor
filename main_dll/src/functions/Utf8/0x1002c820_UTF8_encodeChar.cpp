#include <string.h>
#include "Utf8.h"

// 0x1002c820 -- writes a character as UTF-8, 1 to 3 bytes, into a buffer of 4 bytes that it clears first. Always returns 1. Mistake of the DLL: it
// takes 2 bytes only up to 0x3ff, not up to 0x7ff, so the characters from 0x400 to 0x7ff, Cyrillic among them, get 3. IncommingConvert reads those
// back correctly; to a strict reader they are not UTF-8
int __cdecl UTF8_encodeChar(wchar_t character, char *to)
{
    memset(to, 0, 4);
    if (character < 0x80) {
        to[0] = character;
    }
    else if (character < 0x400) {
        to[0] = ((character >> 6) & 0x1f) | 0xc0;
        to[1] = (character & 0x3f) | 0x80;
    }
    else {
        to[0] = ((character >> 12) & 0xf) | 0xe0;
        to[1] = ((character >> 6) & 0x3f) | 0x80;
        to[2] = (character & 0x3f) | 0x80;
    }
    return 1;
}
