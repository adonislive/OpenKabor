extern int g_0x00605e80[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride

// 0x004bcac9 EQ_Character_OgreCanWorship
#pragma optimize("y", off)
#include "EQ_Character.h"
// 0x004bcac9
char EQ_Character::OgreCanWorship(unsigned char classId, unsigned char deityId)
{
    if (g_0x00799758 == 4) {
        if (deityId == 0)
            return 0;
    }
    return ((unsigned char *)g_0x00605e80)[deityId * 15 + classId];
}
