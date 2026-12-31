// 0x00576030 CXStr::CXStr (Mac / PPC CXStr(const wchar_t*)): from a wide string
#include <string.h>  // wcslen (the real C runtime header)
#pragma optimize("t", on)
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)
struct CXStrRep_0x00576030 { int refcount; int alloc; int length; int encoding; int unknown; char data[4]; };
#include "CXStr.h"
CXStr::CXStr(const unsigned short* wstr) {   // 0x00576030
    int len = wstr ? ((int)wcslen((const wchar_t *)(wstr))) : 0;  // 0x005cb4a1
    int cap = len + 1;
    rep = 0;
    Assure(cap, 1);
    if (rep) {
        ((CXStrRep_0x00576030*)rep)->length = len;
        if (len > 0) { memcpy((char*)rep + 0x14, wstr, cap + cap); return; }
        *(short*)((char*)rep + 0x14) = 0;
    }
}
#pragma optimize("", on)
