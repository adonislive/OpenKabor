// 0x004bcbb4 EQ_Character_FroglokCanWorship - real C++

extern "C" { extern "C++" int g_0x00799758; extern unsigned char g_0x00606360; }  // g_0x00799758 was C, in the extern "C" block

#pragma optimize("s", on)
#include "EQ_Character.h"
// 0x004bcbb4
char EQ_Character::FroglokCanWorship(unsigned char classId, unsigned char deityId) {
    if (g_0x00799758 == 4) {
        if (deityId == 0)
            return 0;
        return (&g_0x00606360)[deityId * 15 + classId];
    }
    if (deityId != 0) return 0; return 1;
}
#pragma optimize("", on)
