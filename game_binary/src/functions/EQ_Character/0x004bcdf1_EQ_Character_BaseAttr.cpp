extern "C" unsigned char g_0x00606578[];   // container of the data around 0x00606578

// 0x004bcdf1 EQ_Character_BaseAttr
// MMOBUGS's list (EQClasses.cpp:4060, after CityCanStart 0x004bcbe9, as here), Mac (__ZN12EQ_Character8BaseAttrEsh, with its
// static table battr) and PPC (BaseAttr__12EQ_CharacterFsUc) name it. Ours was ClassMin, the name our binary's messages give
// ClassMin 0x004bc677 (the two names were swapped). It returns a race's base attribute from the table 0x00606578, 7 a race.
#include "EQ_Character.h"
// 0x004bcdf1
unsigned char EQ_Character::BaseAttr(short raceIndex, unsigned char attributeType)
{
    if (raceIndex == RACE_IKSAR - 1)
        raceIndex = 0xc;
    else if (raceIndex == RACE_VAH_SHIR - 1)
        raceIndex = 0xd;
    return g_0x00606578[raceIndex * 7 + attributeType];   // 0x00606578, 7 bytes a race (the 12 first races, then Iksar, Vah Shir)
}
