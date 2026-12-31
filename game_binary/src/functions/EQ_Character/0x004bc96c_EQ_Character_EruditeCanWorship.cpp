extern int g_0x006057e0[];  // a table
extern int g_0x00799758; // best guess: g_zoneGravityOverride
// 0x004bc96c EQ_Character_EruditeCanWorship
#include "EQ_Character.h"
#include "EQMisc.h"   // DoesFileExist 0x004f2aa1
// 0x004bc96c
char EQ_Character::EruditeCanWorship(unsigned char classId, unsigned char deityId)
{
    unsigned char d = *(volatile unsigned char *)&deityId;
    char r;
    if (d == 3 && !DoesFileExist("paineel.s3d"))   // 0x006066d4
        r = 0;
    else if (g_0x00799758 == 4 && d == 0)
        r = 0;
    else
        r = ((unsigned char *)g_0x006057e0)[d * 14 + classId];
    return r;
}
