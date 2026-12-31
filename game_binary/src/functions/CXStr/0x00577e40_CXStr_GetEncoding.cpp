struct CXStrRep_gse {
    char pad[0xc];
    int field_c;
};
#include "CXStr.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CXStr::GetEncoding() const {   // 0x00577e40
    if (!rep) return 0;
    return ((CXStrRep_gse*)rep)->field_c;
}
