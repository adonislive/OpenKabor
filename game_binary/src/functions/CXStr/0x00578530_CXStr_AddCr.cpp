// 0x00578530 CXStr::AddCr (Mac / PPC AddCr())
#pragma optimize("t", on)
struct CXStrRep_0x00578530 {
    int refcount;
    int alloc;
    int length;
    int encoding;
};
#include "CXStr.h"
void CXStr::AddCr() {   // 0x00578530
    Assure(((CXStrRep_0x00578530*)rep)->length + 1, 0);
    operator+=('\r');
    operator+=('\n');
}
#pragma optimize("", on)
