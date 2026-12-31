// 0x005762c0 CXStr_GetUnicode
#pragma optimize("t", on)
struct CXStrRep_0x005762c0 {
    int refcount;
    int alloc;
    int length;
    int encoding;
    int unknown;
    char data[4];
};
#include "CXStr.h"
unsigned short CXStr::GetUnicode(long pos) const {   // 0x005762c0
    if (!rep) return 0;
    if (pos < 0 || pos >= ((CXStrRep_0x005762c0*)rep)->length) return 0;
    if (((CXStrRep_0x005762c0*)rep)->encoding == 1) return *(short*)((char*)rep + 0x14 + pos * 2);
    if (((CXStrRep_0x005762c0*)rep)->encoding != 0) return 0;
    unsigned char c = *((unsigned char*)rep + 0x14 + pos);
    if (c & 0x80) return (short)0xfffd;
    return (short)(signed char)c;
}
#pragma optimize("", on)
