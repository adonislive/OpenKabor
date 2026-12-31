extern int g_0x00605c90[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bca71 EQ_Character_DwarfCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bca71
char EQ_Character::DwarfCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 0)
            return 0;
    }
    return ((unsigned char *)g_0x00605c90)[deityId * 14 + classId];
}
