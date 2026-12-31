#include "Options.h"

// 0x1001cee0 -- a race's name as it stands in the keys of eqclient.ini (UseLuclinHumanMale). The same as eqgame's
// CDisplay::GetIniRaceName (0x004a4418), but without the Froglok
char * __cdecl GetIniRaceName(int race)
{
    switch (race) {
    case RACE_HUMAN:         strcpy(raceName, "Human"); break;   // 0x100676cc
    case RACE_BARBARIAN:     strcpy(raceName, "Barbarian"); break;   // 0x100676cc
    case RACE_ERUDITE:       strcpy(raceName, "Erudite"); break;   // 0x100676cc
    case RACE_WOOD_ELF:      strcpy(raceName, "WoodElf"); break;   // 0x100676cc
    case RACE_HIGH_ELF:      strcpy(raceName, "HighElf"); break;   // 0x100676cc
    case RACE_DARK_ELF:      strcpy(raceName, "DarkElf"); break;   // 0x100676cc
    case RACE_HALF_ELF:      strcpy(raceName, "HalfElf"); break;   // 0x100676cc
    case RACE_DWARF:         strcpy(raceName, "Dwarf"); break;   // 0x100676cc
    case RACE_TROLL:         strcpy(raceName, "Troll"); break;   // 0x100676cc
    case RACE_OGRE:          strcpy(raceName, "Ogre"); break;   // 0x100676cc
    case RACE_HALFLING:      strcpy(raceName, "Halfling"); break;   // 0x100676cc
    case RACE_GNOME:         strcpy(raceName, "Gnome"); break;   // 0x100676cc
    case RACE_IKSAR:         strcpy(raceName, "Iksar"); break;   // 0x100676cc
    case RACE_VAH_SHIR:      strcpy(raceName, "VahShir"); break;   // 0x100676cc
    default:                 strcpy(raceName, "Unknown"); break;   // 0x100676cc
    }
    return raceName;   // 0x100676cc
}