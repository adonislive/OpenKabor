#include "EQPlayer.h"
// 0x004faa05 /showgrass
// explicit else for *command==0 (twin /combatmusic, /showspelleffects pattern)
//   -> hoists shared PUSH false to entry; bail duplicated in neither-matched + else, tail-merged

extern "C" int g_0x005fb6b4;

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(int, int, int, int); // 0x005e3224 WritePrivateProfileStringA


#include "StringTable.h"
#include "CDisplay.h"
#include "EQWorldData.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // g_ShowGrass




extern "C" int __cdecl UTF8_stricmp(char*, char*);   // 0x00555d15

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_showgrass
// 0x004faa05
void do_showgrass(EQPlayer* unused, char* command)
{
    int zero = 0;
    char zoneName[32];
    char* msg;

    if (*command != zero) {
        msg = g_pStringTable->getString(STR_ON, (bool*)(zero)); // 0x007f9490; 0x00550efe
        if (UTF8_stricmp(command, msg) == zero) {   // 0x00555d15
            if (g_ShowGrass == zero) {
                g_ShowGrass = 1;
                msg = g_pStringTable->getString(STR_GRASS_OBJECTS_ON, (bool*)(zero)); // 0x007f9490; 0x00550efe
                g_pEverQuest->dsp_chat(msg); // 0x005380fd
                WritePrivateProfileStringA((int)&g_0x005fb6b4, (int)"ShowGrass",(int)"TRUE", (int)".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060cb20; 0x00603d60
                if (g_GrassLoaded == zero) {
                    EQPlayer* self = g_pSelf;
                    if (self != (EQPlayer*)zero) {
                        g_pEQWorldData->GetZoneNameFromIndex(self->ZoneId, zoneName); // 0x00523f73
                        g_pDisplay->loadGrassObjects(zoneName); // 0x004b2043
                        g_GrassLoaded = 1;
                    } else {
                        msg = g_pStringTable->getString(STR_GRASS_OBJECTS_WILL_APPEAR_AFTER_ZONING, (bool*)(zero)); // 0x007f9490; 0x00550efe
                        g_pEverQuest->dsp_chat(msg); // 0x005380fd
                        return;
                    }
                }
                g_pDisplay->updateGrassObjects(); // 0x004b1ffa
                return;
            } else {
                msg = g_pStringTable->getString(STR_GRASS_OBJECTS_ALREADY_ON, (bool*)(zero)); // 0x007f9490; 0x00550efe
                g_pEverQuest->dsp_chat(msg); // 0x005380fd
                return;
            }
        }
        msg = g_pStringTable->getString(STR_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
        if (UTF8_stricmp(command, msg) == zero) {   // 0x00555d15
            if (g_ShowGrass == 1) {
                g_ShowGrass = zero;
                msg = g_pStringTable->getString(STR_GRASS_OBJECTS_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
                g_pEverQuest->dsp_chat(msg); // 0x005380fd
                WritePrivateProfileStringA((int)&g_0x005fb6b4, (int)"ShowGrass",(int)"FALSE", (int)".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060cb20; 0x00603da4
                g_pDisplay->hideGrassObjects(); // 0x004b1fd2
                return;
            } else {
                msg = g_pStringTable->getString(STR_GRASS_OBJECTS_ALREADY_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
                g_pEverQuest->dsp_chat(msg); // 0x005380fd
                return;
            }
        }
        msg = g_pStringTable->getString(STR_USAGE_SHOWGRASS_ON_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        if (g_ShowGrass != zero) {
            msg = g_pStringTable->getString(STR_GRASS_OBJECTS_ON, (bool*)(zero)); // 0x007f9490; 0x00550efe
        } else {
            msg = g_pStringTable->getString(STR_GRASS_OBJECTS_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
        }
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        return;
    } else {
        msg = g_pStringTable->getString(STR_USAGE_SHOWGRASS_ON_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        if (g_ShowGrass != zero) {
            msg = g_pStringTable->getString(STR_GRASS_OBJECTS_ON, (bool*)(zero)); // 0x007f9490; 0x00550efe
        } else {
            msg = g_pStringTable->getString(STR_GRASS_OBJECTS_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
        }
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
    }
}
#pragma optimize("y", on)
