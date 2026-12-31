/* 0x10071810 CXStr::PrintString: as sprintf, into the string. Gives the length, -1 without memory; a text of length 0 makes the string empty.
   The DLL's own mistake: nothing checks the length, and a text of more than 32767 characters writes over the stack. */
// COMPILE_FLAGS: /O2
#include <stdio.h>
#include <string.h>
#include "CXStr.h"

int CXStr::PrintString(const char* format, ...)
{
    char buffer[0x8000];
    int length = vsprintf(buffer, format, (char*)(&format + 1));

    if (length > 0) {
        Assure(length + 1, StringEncodingUtf8);
        if (!rep)
            return -1;
        rep->length = length;
        memcpy(rep->utf8, buffer, length);
        rep->utf8[length] = 0;
        return length;
    }
    if (rep)
        FreeRep(rep);
    rep = 0;
    return length;
}
