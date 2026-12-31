extern int g_0x006059c0[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bc9de EQ_Character_HighElfCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bc9de
char EQ_Character::HighElfCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 0)
            return 0;
    }
    return ((unsigned char *)g_0x006059c0)[deityId * 14 + classId];
}
