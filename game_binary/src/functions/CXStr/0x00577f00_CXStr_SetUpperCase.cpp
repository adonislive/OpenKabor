
// 0x00577f00 CXStr::SetUpperCase (Mac / PPC)
#pragma optimize("t", on)
struct CXStrRep_0x00577f00 {
    int refcount;
    int alloc;
    int length;
    int encoding;
    int unknown;
    char data[4];
};
#include "CXStr.h"
void CXStr::SetUpperCase() {   // 0x00577f00
    if (!rep) return;
    AssureCopy();
    if (!rep) return;
    if (((CXStrRep_0x00577f00*)rep)->encoding == 0) {
        char* p = (char*)rep + 0x14;
        char c = *p;
        while (c) {
            if (c >= 'a' && c <= 'z') {
                c -= 0x20;
                *p = c;
            }
            c = *++p;
        }
    } else if (((CXStrRep_0x00577f00*)rep)->encoding == 1) {
        unsigned short* p = (unsigned short*)((char*)rep + 0x14);
        unsigned short w = *p;
        while (w) {
            if (w >= 0x61 && w <= 0x7a) {
                w -= 0x20;
                *p = w;
            }
            w = *++p;
        }
    }
}
#pragma optimize("", on)
