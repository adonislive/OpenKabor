// 0x00577ec0 CXStr::operator wchar_t* (Mac / PPC operator wchar_t*() const)
#pragma optimize("t", on)
#include "CXStr.h"
extern "C" char g_0x00809c80[];   // 0x00809c80, its own symbol
extern int g_CXStrCacheRefCount;   // 0x00809c7c (the block; uses below at offsets into it)
#ifndef _WCHAR_T_DEFINED                  // as VC6's own headers define it (CXStr.h spells it unsigned short)
typedef unsigned short wchar_t;
#define _WCHAR_T_DEFINED
#endif
struct CXStrRep_0x00577ec0 {
    int refcount;
    int alloc;
    int length;
    int encoding;
    int unknown;
    char data[4];
};
struct stub_0x00577ec0 {
    CXStrRep_0x00577ec0* rep;
};
// 0x00577ec0
CXStr::operator wchar_t*() const {   // 0x00577ec0
    if (!((stub_0x00577ec0*)this)->rep) return (wchar_t*)g_0x00809c80;   // 0x00809c80
    if (((stub_0x00577ec0*)this)->rep->encoding == 1) return (wchar_t*)((char*)(((stub_0x00577ec0*)this)->rep) + 0x14);
    ((CXStr*)this)->SetEncoding(1); // 0x00577e50 (a const member that converts the string in place)
    if (!((stub_0x00577ec0*)this)->rep) return (wchar_t*)g_0x00809c80;   // 0x00809c80
    return (wchar_t*)((char*)(((stub_0x00577ec0*)this)->rep) + 0x14);
}
#pragma optimize("", on)
