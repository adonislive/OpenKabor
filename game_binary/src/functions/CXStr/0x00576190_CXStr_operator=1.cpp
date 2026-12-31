// 0x00576190 CXStr::operator=(const char*) (Mac / PPC)
#pragma optimize("t", on)
extern "C" unsigned int __cdecl strlen(const char*);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(strlen, memcpy)
struct CXStrRep_0x00576190 { int refcount; int alloc; int length; int encoding; int unknown; char data[4]; };
#include "CXStr.h"
CXStr& CXStr::operator=(const char* str) {   // 0x00576190
    int len = str ? (int)strlen(str) : 0;
    int cap = len + 1;
    Assure(cap, 0);
    if (rep) {
        if (len > 0) { memcpy((char*)rep + 0x14, str, cap); ((CXStrRep_0x00576190*)rep)->length = len; return *this; }
        *((char*)rep + 0x14) = 0;
        ((CXStrRep_0x00576190*)rep)->length = 0;
    }
    return *this;
}
#pragma optimize("", on)
