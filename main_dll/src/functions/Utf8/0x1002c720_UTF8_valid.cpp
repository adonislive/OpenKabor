#include "Utf8.h"

// 0x1002c720 UTF8_valid (the Mac client's name) -- 1 when the text is valid UTF-8. Otherwise 0, and the text is cut off in front of the first wrong
// character
int __cdecl UTF8_valid(unsigned char *text)
{
    while (*text != 0) {
        int length = UTF8_charValid(text);
        if (length == 0) {
            *text = 0;
            return 0;
        }
        text += length;
    }
    return 1;
}
