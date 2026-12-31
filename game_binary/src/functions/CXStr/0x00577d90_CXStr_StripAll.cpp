
// 0x00577d90 CXStr::StripAll (Mac / PPC StripAll(char))
#pragma optimize("t", on)
struct CXStrRep_7d90 { int refcount; int alloc; int length; int encoding; int unknown; char data[4]; };
#include "CXStr.h"
void CXStr::StripAll(char charToRemove) {   // 0x00577d90
    if (!rep) return;
    if ((unsigned char)charToRemove & 0x80) return;
    AssureCopy();
    if (!rep) return;
    int enc = ((CXStrRep_7d90*)rep)->encoding;
    if (enc == 0) {
        int len = ((CXStrRep_7d90*)rep)->length;
        int i = 0;
        if (len <= 0) return;
        do {
            if (*((char*)rep + 0x14 + i) == charToRemove) {
                Delete(i, 1);
            } else {
                i++;
            }
        } while (i < ((CXStrRep_7d90*)rep)->length);
        return;
    }
    if (enc != 1) return;
    {
        CXStrRep_7d90* r = (CXStrRep_7d90*)rep;
        int len = r->length;
        int i = 0;
        if (len <= 0) return;
        short trimW = (signed char)charToRemove;
        int offset = 0x14;
        do {
            if (*(short*)((char*)r + offset) == trimW) {
                Delete(i, 1);
            } else {
                i++;
                offset += 2;
            }
            r = (CXStrRep_7d90*)rep;
        } while (i < r->length);
    }
}
#pragma optimize("", on)
