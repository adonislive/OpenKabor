extern int g_0x00605f80[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bcaf5 EQ_Character_HalflingCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bcaf5
char EQ_Character::HalflingCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 0 || deityId == 0x10)
            return 0;
    }
    return ((unsigned char *)g_0x00605f80)[deityId * 14 + classId];
}
