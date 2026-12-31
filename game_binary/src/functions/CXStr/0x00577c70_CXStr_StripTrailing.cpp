// 0x00577c70 CXStr::StripTrailing (PPC StripTrailing(char))
#include "CXStr.h"
#pragma optimize("t", on)
struct CXStrRep_0x00577c70 {
    int refcount;
    int alloc;
    int length;
    int encoding;
    int unknown;
    char data[4];
};
struct stub_0x00577c70 {
    CXStrRep_0x00577c70* rep;
};
// 0x00577c70
void CXStr::StripTrailing(char charToTrim) {
    if (!((stub_0x00577c70*)this)->rep) return;
    if ((unsigned char)charToTrim & 0x80) return;
    AssureCopy();
    if (!((stub_0x00577c70*)this)->rep) return;
    if (((stub_0x00577c70*)this)->rep->encoding == 0) {
        while (((stub_0x00577c70*)this)->rep->length > 0 && *((char*)((stub_0x00577c70*)this)->rep + 0x13 + ((stub_0x00577c70*)this)->rep->length) == charToTrim) {
            ((stub_0x00577c70*)this)->rep->length--;
        }
        *((char*)((stub_0x00577c70*)this)->rep + 0x14 + ((stub_0x00577c70*)this)->rep->length) = 0;
    } else if (((stub_0x00577c70*)this)->rep->encoding == 1) {
        while (((stub_0x00577c70*)this)->rep->length > 0 && *(short*)((char*)((stub_0x00577c70*)this)->rep + 0x12 + ((stub_0x00577c70*)this)->rep->length * 2) == (short)(signed char)charToTrim) {
            ((stub_0x00577c70*)this)->rep->length--;
        }
        *(short*)((char*)((stub_0x00577c70*)this)->rep + 0x14 + ((stub_0x00577c70*)this)->rep->length * 2) = 0;
    }
}
#pragma optimize("", on)
