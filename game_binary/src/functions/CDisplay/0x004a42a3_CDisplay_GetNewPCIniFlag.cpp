
// 0x004a42a3 CDisplay_GetNewPCIniFlag
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
#include "CDisplay.h"
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, int, const char*); // 0x005e3218 GetPrivateProfileStringA
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA
#include "EQMisc.h"   // gPlanesOfPowerEnabled, gLuclinEnabled
extern int g_0x007cf1f0; // best guess: g_skillsNeedRefresh
extern int g_0x007cf1f4; // best guess: g_inventoryNeedRefresh
extern "C" int g_0x005fb6b4;
typedef int (__stdcall *GetPrivProfStrFn_INI)(const char*, const char*, const char*, char*, int, const char*);
typedef int (__stdcall *WritePPSFn_INI)(const char*, const char*, const char*, const char*);
#pragma optimize("y", off)
// 0x004a42a3
int CDisplay::GetNewPCIniFlag(int raceID, int isFemale)
{
    char iniValue[256];
    char iniKeyName[256];
    int useLuclinModel = 0;

    if (isFemale == useLuclinModel) {
        sprintf(iniKeyName, "UseLuclin%sMale", GetIniRaceName(raceID));  // 0x005c5f6c; 0x004a4418 GetIniRaceName, the class's own member; 0x00603d7c
    } else {
        sprintf(iniKeyName, "UseLuclin%sFemale", GetIniRaceName(raceID));  // 0x005c5f6c; 0x004a4418 GetIniRaceName, the class's own member; 0x00603d68
    }

    ((GetPrivProfStrFn_INI)(((int)GetPrivateProfileStringA)))((const char*)&g_0x005fb6b4, iniKeyName, (const char*)"*NULL*", iniValue, 0x20, (const char*)".\\eqclient.ini"); // 0x005e3218; 0x005fb6d8, 0x005fbec0; cast kept on purpose (measured): without it the expression is not a function (C2064)

    if (iniValue[0] == '*') {
        if (gLuclinEnabled != 0 || raceID == RACE_VAH_SHIR || gPlanesOfPowerEnabled != 0) {   // 0x007cf1f4; 0x007cf1f0
            useLuclinModel = 1;
            ((WritePPSFn_INI)(((int)WritePrivateProfileStringA)))((const char*)&g_0x005fb6b4, iniKeyName, "TRUE", (const char*)".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; cast kept on purpose (measured): without it the expression is not a function (C2064); 0x00603d60
        }
    } else if (iniValue[0] == 'T' || iniValue[0] == 't' || iniValue[0] == '1') {
        useLuclinModel = 1;
    } else {
        useLuclinModel = 0;
    }

    return useLuclinModel;
}
#pragma optimize("y", on)
