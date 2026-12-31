// 0x00575fa0 CXStr::CXStr(const char*, int) (Mac / PPC)
#pragma optimize("t", on)
extern "C" unsigned int __cdecl strlen(const char*);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(strlen, memcpy)
struct CXStrRep_0x00575fa0 { int refcount; int alloc; int length; int encoding; int unknown; char data[4]; };
#include "CXStr.h"
CXStr::CXStr(const char* str, int maxLen) {   // 0x00575fa0
    *(int*)this = 0;
    int len;
    if (str) {
        len = (int)strlen(str);
    } else {
        len = 0;
    }
    if (len > maxLen) len = maxLen;
    int cap = len + 1;
    Assure(cap, 0);
    if (rep) {
        ((CXStrRep_0x00575fa0*)rep)->length = len;
        if (len > 0) {
            memcpy(((CXStrRep_0x00575fa0*)rep)->data, str, cap);
            ((CXStrRep_0x00575fa0*)rep)->data[len] = 0;
            return;
        }
        ((CXStrRep_0x00575fa0*)rep)->data[0] = 0;
    }
}
#pragma optimize("", on)
