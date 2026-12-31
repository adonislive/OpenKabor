#include <string.h>  // strcpy (the real C runtime header)
extern char g_0x0063d8c8[];
// 0x004bbd39 EQ_Character_getRaceString
// Our code's name. Mac, PPC and MMOBUGS call it Race(short); that can't be the method's name here, because EQ_Character has a
// field Race (EQ_Character.h:592, read below). It returns the race's name for the race id.



#include "StringTable.h"


#include "EQ_Character.h"
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).

char* EQ_Character::getRaceString(short raceId)
{
    if (raceId == -1) {
        raceId = Race;
    }
    int RaceID = (int)raceId;
    char* src;
    switch (RaceID) {
    case RACE_HUMAN:     src = g_pStringTable->getString(STR_HUMAN, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_BARBARIAN:     src = g_pStringTable->getString(STR_BARBARIAN, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_ERUDITE:     src = g_pStringTable->getString(STR_ERUDITE, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_WOOD_ELF:     src = g_pStringTable->getString(STR_WOOD_ELF, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_HIGH_ELF:     src = g_pStringTable->getString(STR_HIGH_ELF, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_DARK_ELF:     src = g_pStringTable->getString(STR_DARK_ELF, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_HALF_ELF:     src = g_pStringTable->getString(STR_HALF_ELF, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_DWARF:     src = g_pStringTable->getString(STR_DWARF, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_TROLL:     src = g_pStringTable->getString(STR_TROLL, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_OGRE:    src = g_pStringTable->getString(STR_OGRE, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_HALFLING:    src = g_pStringTable->getString(STR_HALFLING, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_GNOME:    src = g_pStringTable->getString(STR_GNOME, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_IKSAR:  src = g_pStringTable->getString(STR_IKSAR, 0); goto doit; // 0x007f9490; 0x00550efe
    case RACE_VAH_SHIR:  src = g_pStringTable->getString(STR_VAH_SHIR, 0); goto doit; // 0x007f9490; 0x00550efe
    case 0x14a: src = g_pStringTable->getString(STR_FROGLOK, 0); goto doit; // 0x007f9490; 0x00550efe
    default:    src = g_pStringTable->getString(STR_UNKNOWN, 0); goto doit; // 0x007f9490; 0x00550efe
    }
doit:
    strcpy(g_0x0063d8c8, src);  // 0x005c63c0
    return (char*)0x63d8c8;
}
