/* 0x100716d0 CXStr::operator=(const char*): the string becomes a copy of a text in UTF-8, or empty for NULL. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "CXStr.h"

CXStr& CXStr::operator=(const char* s)
{
    int length = s ? (int)strlen(s) : 0;
    int size = length + 1;

    Assure(size, StringEncodingUtf8);
    if (rep) {
        if (length > 0) {
            memcpy(rep->utf8, s, size);
            rep->length = length;
            return *this;
        }
        rep->utf8[0] = 0;
        rep->length = 0;
    }
    return *this;
}
