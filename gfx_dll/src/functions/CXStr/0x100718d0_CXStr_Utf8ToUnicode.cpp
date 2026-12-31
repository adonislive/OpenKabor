/* 0x100718d0 CXStr::Utf8ToUnicode: changes a text from UTF-8 to wide characters; `size`: how many of those there is room for, the 0 at the end
   counted, and one more. Gives the length without the 0, -1 without that room, -2 for a bad argument. Bytes that are no
   valid character become 0xfffd, so a character of four bytes becomes four of them. eqgame's, but for the check of three-byte characters. */
// COMPILE_FLAGS: /O2
#include "CXStr.h"

int CXStr::Utf8ToUnicode(const char* from, wchar_t* to, int size)
{
    unsigned char c, second;
    unsigned char* next;
    wchar_t *at, *end;
    int result;

    if (from == 0)
        return -2;
    if (to == 0)
        return -2;
    if (size <= 0)
        return -2;
    at = to;
    end = to + size - 1;
    while (1) {
        if (at > end) {
            result = -1;
            break;
        }
        c = *from;
        if (c == 0) {
            *at++ = 0;
            result = at > end ? -1 : at - to - 1;
            break;
        }
        if (!(c & 0x80)) {
            *at++ = (char)c;
            from++;
        } else if (!(c & 0x40)) {
            from++;
            *at++ = 0xfffd;
        } else if (!(c & 0x20)) {
            if (!(c & 0x1f)) {
                from++;
                *at++ = 0xfffd;
            } else {
                next = (unsigned char*)from + 1;
                if ((*next & 0xc0) != 0x80) {
                    from++;
                    *at++ = 0xfffd;
                } else {
                    *at++ = (short)(char)(*next & 0x3f) | (short)(char)(c & 0x1f) << 6;
                    from += 2;
                }
            }
        } else if (!(c & 0x10)) {
            second = from[1];
            if (((c & 0x1f) | (second & 0x20)) == 0) {
                from++;
                *at++ = 0xfffd;
            } else if ((second & 0xc0) != 0x80) {
                from++;
                *at++ = 0xfffd;
            } else {
                next = (unsigned char*)from + 2;
                if ((*next & 0xc0) != 0x80) {
                    from += 2;
                    *at++ = 0xfffd;
                } else {
                    *at++ = (((short)(char)(c & 0xf) << 6 | (short)(char)(second & 0x3f)) << 6) | (short)(char)(*next & 0x3f);
                    from += 3;
                }
            }
        } else {
            from++;
            *at++ = 0xfffd;
        }
    }
    return result;
}
