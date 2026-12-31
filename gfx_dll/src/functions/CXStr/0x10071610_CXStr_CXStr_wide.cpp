/* 0x10071610 CXStr::CXStr(const wchar_t*): makes a string from a text of wide characters; NULL makes an empty one. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "CXStr.h"

CXStr::CXStr(const wchar_t* s)
{
    int length = s ? (int)wcslen(s) : 0;
    int size = length + 1;

    rep = 0;
    Assure(size, StringEncodingUnicode);
    if (rep) {
        rep->length = length;
        if (length > 0) {
            memcpy(rep->unicode, s, size + size);
            return;
        }
        rep->unicode[0] = 0;
    }
}
