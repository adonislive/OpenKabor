// 0x004bca36 EQ_Character_HalfElfCanWorship - real C++

extern "C" { extern "C++" int g_0x00799758; extern unsigned char g_0x00605ba0; }  // g_0x00799758 was C, in the extern "C" block

#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bca36
char EQ_Character::HalfElfCanWorship(unsigned char classId, unsigned char deityId) {
    int exp = g_0x00799758;
    if (exp == 2) {
        if (deityId != 0xe) return 0; return 1;
    }
    if (exp == 4) {
        if (deityId == 0)
            return 0;
    }
    return (&g_0x00605ba0)[deityId * 14 + classId];
}
#pragma optimize("y", on)
