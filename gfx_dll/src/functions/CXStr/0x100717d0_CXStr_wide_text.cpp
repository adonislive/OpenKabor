/* 0x100717d0 CXStr::operator wchar_t*: gives the text in wide characters, never NULL; it changes the string itself to them for that, although
   it is const. The place is good until the string changes. */
// COMPILE_FLAGS: /O2
#include "CXStr.h"

extern wchar_t emptyUnicode[];           /* 0x10646588: the empty wide text, in CXStr_data.cpp */

CXStr::operator wchar_t*() const
{
    if (!rep)
        return emptyUnicode;   /* 0x10646588 */
    if (rep->encoding == StringEncodingUnicode)
        return rep->unicode;
    ((CXStr*)this)->Assure(rep->length + 1, StringEncodingUnicode);
    if (!rep)
        return emptyUnicode;   /* 0x10646588 */
    return rep->unicode;
}
