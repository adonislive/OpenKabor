// 0x00575f30 CXStr::CXStr(const char*) (Mac / PPC)
#pragma optimize("t", on)
extern "C" unsigned int __cdecl strlen(const char*);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(strlen, memcpy)
#include "CXStr.h"
struct CXStrRep_0x00575f30 { int refcount; int alloc; int length; int encoding; int unknown; char data[4]; };
CXStr::CXStr(const char* str) {   // 0x00575f30
    int len = str ? (int)strlen(str) : 0;
    int cap = len + 1;
    rep = 0;
    Assure(cap, 0);
    if (rep) {
        ((CXStrRep_0x00575f30*)rep)->length = len;
        if (len > 0) { memcpy((char*)rep + 0x14, str, cap); return; }
        *((char*)rep + 0x14) = 0;
    }
}
#pragma optimize("", on)
