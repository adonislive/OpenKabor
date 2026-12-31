// 0x00576310 CXStr_SetUnicode
#pragma optimize("t", on)
struct CXStrRep_0x00576310 {
    int refcount;
    int alloc;
    int length;
    int encoding;
    int unknown;
    char data[4];
};
#include "CXStr.h"
unsigned short CXStr::SetUnicode(long pos, unsigned short character) {   // 0x00576310
    if (!rep) {
        Assure(1, 1);
        if (!rep) return 0;
        *(short*)(((CXStrRep_0x00576310*)rep)->data) = 0;
    } else {
        AssureCopy();
    }
    if (!rep) return 0;
    if (pos < 0 || pos >= ((CXStrRep_0x00576310*)rep)->length) return 0;
    if (((CXStrRep_0x00576310*)rep)->encoding == 1) {
        *(short*)((char*)rep + 0x14 + pos * 2) = (short)character;
        return (short)character;
    }
    if (((CXStrRep_0x00576310*)rep)->encoding != 0) return 0;
    if (character & 0xff80) return 0;
    *((char*)rep + 0x14 + pos) = (char)character;
    return (short)character;
}
#pragma optimize("", on)
