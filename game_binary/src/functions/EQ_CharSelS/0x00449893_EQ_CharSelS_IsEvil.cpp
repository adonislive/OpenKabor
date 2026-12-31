// 0x00449893 EQ_CharSelS_IsEvil
#include "EQ_CharSelS.h"
#include "EQ_Character.h"   // the constants this file now names
char EQ_CharSelS::IsEvil(int race, int cls, int deity)   // 0x00449893
{
    char ret = 0;
    if(race == RACE_TROLL || race == RACE_OGRE || race == RACE_DARK_ELF || race == RACE_IKSAR) ret = 1;
    if(cls == CLASS_NECROMANCER || cls == CLASS_SHADOWKNIGHT) ret = 1;
    if(deity == 1 || deity == 3 || deity == 4 || deity == DEITY_BERTOXXULOUS || deity == DEITY_CAZIC_THULE || deity == DEITY_INNORUUK) ret = 1;   // deity 1, 3, 4: char-create deity choices, not deity ids
    return ret;
}
