extern "C" int g_0x00799770; // best guess: languageId; C, decided for this address
extern int g_0x007cf1f0; // best guess: g_skillsNeedRefresh
extern int g_0x007cf1f4; // best guess: g_inventoryNeedRefresh

// 0x004a4361 CDisplay_ShouldLoadNewPcModel
#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQMisc.h"   // g_LocaleIndex
extern "C" char g_0x005fb6b4[];
int GetEQClientIniFlag(char*, char*, char*);   // 0x0055b947



#pragma optimize("y", off)
// 0x004a4361
int CDisplay::ShouldLoadNewPcModel(int raceId, int gender) {
    if (raceId == RACE_VAH_SHIR) {
        return (GetNewPCIniFlag(0x82, gender) == 1);
    }
    if (gLuclinEnabled || gPlanesOfPowerEnabled || g_LocaleIndex == 1) {   // 0x007cf1f0; 0x007cf1f4
        if (GetEQClientIniFlag(g_0x005fb6b4, "AllLuclinPcModelsOff", "FALSE") != 1) {   // 0x0055b947; 0x00603d8c; 0x00603da4
            if (GetNewPCIniFlag(raceId, gender) == 1) return 1;
            if (raceId == RACE_HUMAN) {
                if (GetNewPCIniFlag(3, gender) == 1) return 1;
            } else if (raceId == RACE_WOOD_ELF) {
                if (GetNewPCIniFlag(6, gender) == 1) return 1;
                if (GetNewPCIniFlag(7, gender) == 1) return 1;
                if (GetNewPCIniFlag(5, gender) == 1) return 1;
            }
        }
    }
    return 0;
}
#pragma optimize("y", on)
