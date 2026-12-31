// 0x00577f70 CXStr::SetLowerCase (PPC)
#include "CXStr.h"
#pragma optimize("t", on)
struct CXStrRep_0x00577f70 {
    int refcount;
    int alloc;
    int length;
    int encoding;
    int unknown;
    char data[4];
};
struct stub_0x00577f70 {
    CXStrRep_0x00577f70* rep;
};
// 0x00577f70
void CXStr::SetLowerCase() {
    if (!((stub_0x00577f70*)this)->rep) return;
    AssureCopy();
    if (!((stub_0x00577f70*)this)->rep) return;
    if (((stub_0x00577f70*)this)->rep->encoding == 0) {
        char* p = (char*)((stub_0x00577f70*)this)->rep + 0x14;
        char c = *p;
        while (c) {
            if (c >= 'A' && c <= 'Z') {
                c += 0x20;
                *p = c;
            }
            c = *++p;
        }
    } else if (((stub_0x00577f70*)this)->rep->encoding == 1) {
        unsigned short* p = (unsigned short*)((char*)((stub_0x00577f70*)this)->rep + 0x14);
        unsigned short w = *p;
        while (w) {
            if (w >= 0x41 && w <= 0x5a) {
                w += 0x20;
                *p = w;
            }
            w = *++p;
        }
    }
}
#pragma optimize("", on)
