/* 0x100715a0 CXStr::CXStr(const char*): makes a string from a text in UTF-8; NULL makes an empty one. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "CXStr.h"

CXStr::CXStr(const char* s)
{
    int length = s ? (int)strlen(s) : 0;
    int size = length + 1;

    rep = 0;
    Assure(size, StringEncodingUtf8);
    if (rep) {
        rep->length = length;
        if (length > 0) {
            memcpy(rep->utf8, s, size);
            return;
        }
        rep->utf8[0] = 0;
    }
}
