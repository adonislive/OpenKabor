extern int g_0x006058d0[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bc9ac EQ_Character_ElfCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bc9ac
char EQ_Character::ElfCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 0 || deityId == 0x10)
            return 0;
    }
    return ((unsigned char *)g_0x006058d0)[deityId * 14 + classId];
}
