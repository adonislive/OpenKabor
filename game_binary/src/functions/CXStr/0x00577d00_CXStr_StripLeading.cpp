// 0x00577d00 CXStr::StripLeading (PPC StripLeading(char))
// Source shape: no cached encoding local; the encoding is read straight off rep and each branch has its own counter, so rep's
// load takes EAX first, as in the original.
#include "CXStr.h"
#pragma optimize("t", on)
struct CXStrRep_7d00 { int refcount; int alloc; int length; int encoding; int unknown; char data[4]; };
struct stub_7d00 {
    CXStrRep_7d00* rep;
};
// 0x00577d00
void CXStr::StripLeading(char charToTrim) {
    if (!((stub_7d00*)this)->rep) return;
    if ((unsigned char)charToTrim & 0x80) return;
    AssureCopy();
    if (!((stub_7d00*)this)->rep) return;
    if (((stub_7d00*)this)->rep->encoding == 0) {
        int len = ((stub_7d00*)this)->rep->length;
        int i = 0;
        while (i < len && *((char*)((stub_7d00*)this)->rep + 0x14 + i) == charToTrim) {
            i++;
        }
        if (i == 0) return;
        CopySelf(i, 0xffff);
        return;
    }
    if (((stub_7d00*)this)->rep->encoding != 1) return;
    {
        int len = ((stub_7d00*)this)->rep->length;
        int i = 0;
        while (i < len && *(short*)((char*)((stub_7d00*)this)->rep + 0x14 + i * 2) == (short)(signed char)charToTrim) {
            i++;
        }
        if (i == 0) return;
        CopySelf(i, 0xffff);
    }
}
#pragma optimize("", on)
