extern int g_0x00605d80[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bca9d EQ_Character_TrollCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bca9d
char EQ_Character::TrollCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 0)
            return 0;
    }
    return ((unsigned char *)g_0x00605d80)[deityId * 15 + classId];
}
