/* 0x10071a40 CXStr::UnicodeToUtf8 (the same as eqgame's): changes a text from wide characters to UTF-8; `size`: the bytes there is room for,
   the 0 at the end counted, and one more. Gives the length without the 0, -1 without that room, -2 for a bad argument.
   The DLL's own mistake: it looks for room only before each character, so when the room runs out it can write up to two bytes behind it.
   CXStr::Assure 0x100710f0 works the length out beforehand, so there it does not happen. */
// COMPILE_FLAGS: /O2
#include "CXStr.h"

int CXStr::UnicodeToUtf8(const wchar_t* from, char* to, int size)
{
    if (from == 0)
        return -2;
    if (to == 0)
        return -2;
    if (size <= 0)
        return -2;

    unsigned char* at = (unsigned char*)to;
    unsigned char* end = (unsigned char*)to + size - 1;
    int result;

    while (1) {
        if (at > end)
            { result = -1; goto done; }
        wchar_t c = *from;
        if (c == 0) {
            *at++ = 0;
            break;
        }
        if (c < 0x80) {
            *at++ = ((unsigned char*)from)[0];
            from++;
        } else if (c < 0x800) {
            unsigned int work = c;
            *at++ = (unsigned char)((work >> 6) & 0x1f) | 0xc0;
            *at++ = (unsigned char)(((unsigned char*)from)[0] & 0x3f) | 0x80;
            from++;
        } else {
            unsigned int work = c;
            *at++ = (unsigned char)((work >> 12) & 0xf) | 0xe0;
            *at++ = (unsigned char)((*from >> 6) & 0x3f) | 0x80;
            *at++ = (unsigned char)(((unsigned char*)from)[0] & 0x3f) | 0x80;
            from++;
        }
    }
    if (at > end)
        result = -1;
    else
        result = at - (unsigned char*)to - 1;
done:
    return result;
}
