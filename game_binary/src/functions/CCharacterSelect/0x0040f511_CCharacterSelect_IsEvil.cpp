#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names

// 0x0040f511 CCharacterSelect_IsEvil
// PPC's (IsEvil__16CCharacterSelectFiii) and MMOBUGS's list's name (EQClasses.h:1087, unsigned char IsEvil(int,int,int));
// ours: IsSpecialLocationRequired, a free __stdcall IsSpecialLocationRequired_impl that its caller reached through a
// union. eqgame calls it with this in ECX, and the body doesn't use it. 1 for a troll, ogre, dark elf or iksar, a
// necromancer or shadow knight, or an evil deity; our EQ_CharSelS::IsEvil 0x00449893 makes the same test for the old
// UI. Caller: SetLoadZonePlayerLocation 0x0040f858.
#include "CCharacterSelect.h"
unsigned char CCharacterSelect::IsEvil(int race, int classId, int deity)   // 0x0040f511 (unsigned char: MMOBUGS's list; ours was int)
{
    int result = 0;
    if (race == RACE_TROLL || race == RACE_OGRE || race == RACE_DARK_ELF || race == RACE_IKSAR ||
        classId == CLASS_NECROMANCER || classId == CLASS_SHADOWKNIGHT ||
        deity == 1 || deity == 3 || deity == 4 ||
        deity == DEITY_BERTOXXULOUS || deity == DEITY_CAZIC_THULE || deity == DEITY_INNORUUK)
        result = 1;
    return result;
}
