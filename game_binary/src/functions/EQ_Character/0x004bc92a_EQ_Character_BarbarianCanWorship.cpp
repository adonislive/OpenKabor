extern int g_0x006056e0[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bc92a EQ_Character_BarbarianCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bc92a
char EQ_Character::BarbarianCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 7) {
            if (classId == CLASS_WARRIOR - 1 || classId == CLASS_SHAMAN - 1)
                return 1;
        } else if (deityId == 0) {
            return 0;
        }
    }
    return ((unsigned char *)g_0x006056e0)[deityId * 15 + classId];
}
