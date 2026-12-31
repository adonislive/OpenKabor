#include <string.h>
#include "Utf8.h"

// 0x1002c750 IncommingConvert (the Mac client's name) -- turns UTF-8 into a wide text, which stays until the next call. The caller's text is cut off in
// front of a wrong character. Returns 0 instead of a text when a character has 4 bytes or more. Mistake of the DLL: most callers don't test for that 0
// and copy from the null pointer
wchar_t * __cdecl IncommingConvert(const char *text)
{
    memset(in_buffer, 0, sizeof(in_buffer));   // 0x1022c990
    UTF8_valid((unsigned char *)text);
    const char *from = text;
    for (wchar_t *to = in_buffer; *from != 0; to++) {   // 0x1022c990
        switch (*from & 0x80) {
        case 0x80:
            if ((*from & 0x40) != 0) {
                if ((*from & 0x20) != 0) {
                    if ((*from & 0x10) != 0)
                        return 0;
                    *to = from[2] & 0x3f;
                    *to |= (from[1] & 0x3f) << 6;
                    *to |= from[0] << 12;
                    from += 3;
                }
                else {
                    *to = from[1] & 0x3f;
                    *to |= (from[0] & 0x1f) << 6;
                    from += 2;
                }
            }
            break;
        case 0:
            *to = *from++;
            break;
        default:
            return emptyWideText;   // 0x1005e12c; never happens, but the bytes have it
        }
    }
    return in_buffer;   // 0x1022c990
}
