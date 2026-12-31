extern int g_0x00606070[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bcb27 EQ_Character_GnomeCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bcb27
char EQ_Character::GnomeCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 0)
            return 0;
    }
    return ((unsigned char *)g_0x00606070)[deityId * 14 + classId];
}
