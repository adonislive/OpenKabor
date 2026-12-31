
// 0x005ab0e0 CXStr::GetStringCharacterAtIndex (our name; no hint names it): the character at the index, or 0 when the string is
// empty or the index is not below its length; a string of encoding 0 gives its byte directly, another goes through GetChar 0x00576210
#pragma optimize("s", off)
#pragma optimize("t", on)

// Left on purpose: CXStr_rep_g is the CXStr rep's layout (the length at +0x08, the encoding at +0x0C, the characters at +0x14); the
// source has no class for the rep (CXStr.h keeps it as int rep), so this file declares the part it reads.
struct CXStr_rep_g {
    char pad1[8];
    int length;
    int encoding;
    int pad2;
    char data[1];
};

#include "CXStr.h"

char CXStr::GetStringCharacterAtIndex(int index)   // 0x005ab0e0
{
    CXStr_rep_g* r = (CXStr_rep_g*)rep;
    if (!r)
        return 0;
    // Left on purpose (measured): read plainly (r->length), the length gives other code of the same size
    int len = *((volatile int*)&r->length);
    if (index >= len)
        return 0;
    if (!r->encoding)
        return r->data[index];
    return GetChar(index); // 0x00576210
}
#pragma optimize("", on)
