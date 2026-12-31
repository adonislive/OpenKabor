// 0x005774c0 CXStr::operator+= (Mac / PPC operator+=(wchar_t); VC6's wchar_t is unsigned short)
#pragma optimize("t", on)
struct CXStrRep_0x005774c0 {
    int refcount;
    int alloc;
    int length;
    int encoding;
    int unknown;
    char data[4];
};
#include "CXStr.h"
void CXStr::operator+=(unsigned short character) {   // 0x005774c0
    if (character == 0) return;
    int len = rep ? ((CXStrRep_0x005774c0*)rep)->length : 0;
    Assure(len + 2, 1);
    if (rep == 0) return;
    *(short*)(((CXStrRep_0x005774c0*)rep)->data + ((CXStrRep_0x005774c0*)rep)->length * 2) = character;
    ((CXStrRep_0x005774c0*)rep)->length++;
    *(short*)(((CXStrRep_0x005774c0*)rep)->data + ((CXStrRep_0x005774c0*)rep)->length * 2) = 0;
}
#pragma optimize("", on)
