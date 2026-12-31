// 0x004fffdd /dopropertinting
#include <string.h>  // _stricmp (the real C runtime header)
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(char*, char*, char*, char*);     // 0x005e3224 IAT slot for WritePrivateProfileStringA


extern "C" char g_0x005fb6b4;   // "Defaults"

#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_dopropertinting
// 0x004fffdd
void do_dopropertinting(EQPlayer* unused, char* arg)
{
    if (arg == 0 || *arg == 0) goto error;

    if (_stricmp(arg, "off") == 0) {  // 0x005ca3d0; 0x005fb3a0
        WritePrivateProfileStringA( // 0x005e3224
            &g_0x005fb6b4, "DoProperTinting", "FALSE", ".\\eqclient.ini");   // 0x0060dc24; 0x00603da4; 0x005fb6d8
        g_pEverQuest->dsp_chat("Proper Tinting will be *OFF* next time you zone.", 0x111, 1); // 0x00537f99; 0x0060dbf0
        return;
    }

    if (_stricmp(arg, "on") != 0) return;  // 0x005ca3d0; 0x006016e4

    WritePrivateProfileStringA( // 0x005e3224
        &g_0x005fb6b4, "DoProperTinting", "TRUE", ".\\eqclient.ini");   // 0x0060dc24; 0x00603d60; 0x005fb6d8
    g_pEverQuest->dsp_chat("Proper Tinting will be *ON* next time you zone.", 0x111, 1); // 0x00537f99; 0x0060dbc0
    return;

error:
    g_pEverQuest->dsp_chat("Usage: /dopropertinting <on/off>", 0x111, 1); // 0x00537f99; 0x0060db9c
    g_pEverQuest->dsp_chat(" This turns on or off the proper armor tinting on luclin character models.", 0x111, 1); // 0x00537f99; 0x0060db50
}
