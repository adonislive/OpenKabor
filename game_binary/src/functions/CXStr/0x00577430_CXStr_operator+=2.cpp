// 0x00577430 CXStr_operator+= char
#pragma optimize("t", on)
struct CXStrRep_0x00577430 { int refcount; int alloc; int length; int encoding; int unknown; char data[4]; };
#include "CXStr.h"
void CXStr::operator+=(char character) {   // 0x00577430
    if (!character) return;
    if (character & 0x80) return;
    int len = rep ? ((CXStrRep_0x00577430*)rep)->length : 0;
    int enc = GetEncoding();
    Assure(len + 2, enc);
    if (!rep) return;
    if (((CXStrRep_0x00577430*)rep)->encoding == 0) {
        *((char*)rep + 0x14 + ((CXStrRep_0x00577430*)rep)->length) = character;
        ((CXStrRep_0x00577430*)rep)->length++;
        *((char*)rep + 0x14 + ((CXStrRep_0x00577430*)rep)->length) = 0;
    } else if (((CXStrRep_0x00577430*)rep)->encoding == 1) {
        *(short*)((char*)rep + 0x14 + ((CXStrRep_0x00577430*)rep)->length * 2) = (short)(signed char)character;
        ((CXStrRep_0x00577430*)rep)->length++;
        *(short*)((char*)rep + 0x14 + ((CXStrRep_0x00577430*)rep)->length * 2) = 0;
    }
}
#pragma optimize("", on)
