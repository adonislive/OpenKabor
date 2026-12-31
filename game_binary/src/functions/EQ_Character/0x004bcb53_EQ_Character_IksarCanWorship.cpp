extern int g_0x00606160[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bcb53 EQ_Character_IksarCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bcb53
char EQ_Character::IksarCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 0)
            return 0;
    }
    return ((unsigned char *)g_0x00606160)[deityId * 15 + classId];
}
