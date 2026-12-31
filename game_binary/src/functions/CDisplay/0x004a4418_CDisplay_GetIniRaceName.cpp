
// 0x004a4418 CDisplay_GetIniRaceName
// Technique: single switch with all cases + strcpy in each case generates push+jmp pattern
// Case order: 0x14a before 0x82 to match compiler's handler placement order
#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
extern "C" char* __cdecl strcpy(char*, const char*);
extern char g_0x0063be94[];

// 0x004a4418
char* CDisplay::GetIniRaceName(int raceID)
{
    switch (raceID) {
        case RACE_HUMAN: strcpy(g_0x0063be94, "Human"); break;   // 0x00603e24
        case RACE_BARBARIAN: strcpy(g_0x0063be94, "Barbarian"); break;   // 0x00603e18
        case RACE_ERUDITE: strcpy(g_0x0063be94, "Erudite"); break;   // 0x00603e10
        case RACE_WOOD_ELF: strcpy(g_0x0063be94, "WoodElf"); break;   // 0x00603e08
        case RACE_HIGH_ELF: strcpy(g_0x0063be94, "HighElf"); break;   // 0x00603e00
        case RACE_DARK_ELF: strcpy(g_0x0063be94, "DarkElf"); break;   // 0x00603df8
        case RACE_HALF_ELF: strcpy(g_0x0063be94, "HalfElf"); break;   // 0x00603df0
        case RACE_DWARF: strcpy(g_0x0063be94, "Dwarf"); break;   // 0x00603de8
        case RACE_TROLL: strcpy(g_0x0063be94, "Troll"); break;   // 0x00603de0
        case RACE_OGRE: strcpy(g_0x0063be94, "Ogre"); break;   // 0x00603dd8
        case RACE_HALFLING: strcpy(g_0x0063be94, "Halfling"); break;   // 0x00603dcc
        case RACE_GNOME: strcpy(g_0x0063be94, "Gnome"); break;   // 0x00603dc4
        case RACE_IKSAR: strcpy(g_0x0063be94, "Iksar"); break;   // 0x00603dbc
        case 0x14a: strcpy(g_0x0063be94, "Froglok"); break;   // 0x00603db4
        case RACE_VAH_SHIR: strcpy(g_0x0063be94, "VahShir"); break;   // 0x00603dac
        default: strcpy(g_0x0063be94, "Unknown"); break;   // 0x005fcbf8
    }
    return g_0x0063be94;
}
