extern int g_0x006055f0[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bc8ee EQ_Character_HumanCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bc8ee
char EQ_Character::HumanCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 0xf) {
            if (classId == CLASS_MONK - 1)
                return 1;
        } else if (deityId == 0) {
            return 0;
        }
    }
    return ((unsigned char *)g_0x006055f0)[deityId * 14 + classId];
}
