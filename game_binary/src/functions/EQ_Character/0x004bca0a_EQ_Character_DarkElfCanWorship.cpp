extern int g_0x00605ab0[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bca0a EQ_Character_DarkElfCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bca0a
char EQ_Character::DarkElfCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 0)
            return 0;
    }
    return ((unsigned char *)g_0x00605ab0)[deityId * 14 + classId];
}
