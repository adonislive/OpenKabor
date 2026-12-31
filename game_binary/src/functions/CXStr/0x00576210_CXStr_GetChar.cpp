
// 0x00576210 CXStr_GetChar
typedef unsigned short wchar_t;
struct CXStrRep_0x00576210 { int rc, f4, len, typ, f10; char d[1]; };
inline char GetCharFromRep(CXStrRep_0x00576210* r, int i, int t) {   // 0x00576210
    if (!t) return r->d[i];
    if (t != 1) return 0;
    wchar_t wc = *(wchar_t*)(r->d + i + i);
    if (wc & 0x80) return (char)-1;
    return (char)wc;
}
#include "CXStr.h"
#pragma optimize("t", on)
char CXStr::GetChar(long i) const {   // 0x00576210
    CXStrRep_0x00576210* r = (CXStrRep_0x00576210*)rep;
    if (!r) return 0;
    if (i < 0 || i >= r->len) return 0;
    return GetCharFromRep(r, i, r->typ);   // 0x00576210
}
