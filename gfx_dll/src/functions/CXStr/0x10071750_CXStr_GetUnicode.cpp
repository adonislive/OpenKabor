/* 0x10071750 CXStr::GetUnicode: gives the character at `index`, 0 outside the text. In a string that is still in UTF-8 it counts bytes, and
   gives 0xfffd for every byte of a character above 127: SetEncoding(StringEncodingUnicode) comes first. */
// COMPILE_FLAGS: /O2
#include "CXStr.h"

wchar_t CXStr::GetUnicode(long index) const
{
    if (!rep)
        return 0;
    if (index < 0 || index >= rep->length)
        return 0;
    if (rep->encoding == StringEncodingUnicode)
        return rep->unicode[index];
    if (rep->encoding != StringEncodingUtf8)
        return 0;
    unsigned char c = rep->utf8[index];
    if (c & 0x80)
        return (short)0xfffd;
    return (short)(signed char)c;
}
