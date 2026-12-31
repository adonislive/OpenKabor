// 0x00575ef0 CXStr::CXStr(char) (Mac / PPC): a string of one character
#pragma optimize("t", on)
struct CXStrRep_0x00575ef0 {
    int refcount;
    int alloc;
    int length;
    int encoding;
    int unknown;
    char data[4];
};
#include "CXStr.h"
CXStr::CXStr(char character) {   // 0x00575ef0
    rep = 0;
    Assure(2, 0);
    if (rep != 0) {
        ((CXStrRep_0x00575ef0*)rep)->length = 1;
        ((CXStrRep_0x00575ef0*)rep)->data[0] = character;
        ((CXStrRep_0x00575ef0*)rep)->data[1] = 0;
    }
}
#pragma optimize("", on)
