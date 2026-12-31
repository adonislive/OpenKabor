// 0x004fda22 /dynamiclights
// The fall-through form of do_tracksort 0x004f98b1: cond1 falls through to the OFF tail.

extern "C" char g_0x005fb6b4;

extern "C" int UTF8_strnicmp(char*, char*, int);   // 0x00555db4

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_ShowDynamicLights

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA

class EQPlayer;   // Mac / PPC parameter type of do_dynamiclights
// 0x004fda22
void do_dynamiclights(EQPlayer* unused_param, char* arg)
{
    if (UTF8_strnicmp(arg, g_pStringTable->getString(STR_OFF, 0), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_ShowDynamicLights = 0;
    } else if (UTF8_strnicmp(arg, g_pStringTable->getString(STR_ON, 0), 2) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_ShowDynamicLights = 1;
        goto on_lbl;
    } else {
        g_ShowDynamicLights = (g_ShowDynamicLights != 1);
        if (g_ShowDynamicLights == 1) goto on_lbl;
    }
    WritePrivateProfileStringA(&g_0x005fb6b4, "ShowDynamicLights","FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060cd78; 0x00603da4
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_DYNAMIC_LIGHTS_WILL_BE_OFF_THE, 0), 0x111, 1); // 0x007f9490; 0x00550efe
    return;
on_lbl:
    WritePrivateProfileStringA(&g_0x005fb6b4, "ShowDynamicLights","TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060cd78; 0x00603d60
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_DYNAMIC_LIGHTS_WILL_BE_ON_THE, 0), 0x111, 1); // 0x007f9490; 0x00550efe
}
