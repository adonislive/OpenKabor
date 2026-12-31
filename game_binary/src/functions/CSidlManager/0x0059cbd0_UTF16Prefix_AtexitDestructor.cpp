// 0x0059cbd0 UTF16Prefix_AtexitDestructor: frees g_UTF16Prefix's string (CXStr::FreeRep 0x00575dc0) and zeroes it
#include "CXStr.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
class ObjCbd0 {
public:
    volatile int first;
};
extern "C" ObjCbd0 g_UTF16Prefix;   // 0x00809d80
void UTF16Prefix_AtexitDestructor() {   // 0x0059cbd0
    int p = g_UTF16Prefix.first;   // 0x00809d80
    if (p) {
        ((CXStr*)(&g_UTF16Prefix))->FreeRep(p); // 0x00809d80; 0x00575dc0
    }
    g_UTF16Prefix.first = 0;   // 0x00809d80
}
