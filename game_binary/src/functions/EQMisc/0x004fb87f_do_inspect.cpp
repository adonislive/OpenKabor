
// 0x004fb87f /inspect
// Twin: do_music 0x004ff4f8 (zero_cache, IF/ELSE IF/ELSE with WritePrivateProfile)
// Twin: 0x004fbad0 /log (same class)
// Note: uses UTF8_stricmp for first check, regular stricmp for second.

#include <string.h>  // _stricmp (the real C runtime header)
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(char*, char*, char*, char*);   // 0x005e3224 IAT slot for WritePrivateProfileStringA

extern "C" char g_0x005fb6b4;  // "Defaults"

extern "C" int __cdecl UTF8_stricmp(char*, char*);   // 0x00555d15; UTF8_stricmp


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_InspectOthers

class EQPlayer;   // Mac / PPC parameter type of do_inspect
// 0x004fb87f
void do_inspect(EQPlayer* unused, char* command_arg)
{
    int zero = 0;

    if (UTF8_stricmp(command_arg, g_pStringTable->getString(STR_ON, (bool*)(zero))) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
        g_InspectOthers = 1;
        WritePrivateProfileStringA( // 0x005e3224
            &g_0x005fb6b4, "InspectOthers","TRUE", ".\\eqclient.ini");   // 0x0060cba8; 0x00603d60; 0x005fb6d8
    }
    else if (_stricmp(command_arg, g_pStringTable->getString(STR_OFF, (bool*)(zero))) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        g_InspectOthers = zero;
        WritePrivateProfileStringA( // 0x005e3224
            &g_0x005fb6b4, "InspectOthers","FALSE", ".\\eqclient.ini");   // 0x0060cba8; 0x00603da4; 0x005fb6d8
    }
    else {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_TURNS_ON_OFF_THE_ABILITY_TO, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_INSPECT_ON_OFF, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
    }

    if (g_InspectOthers != zero) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_CURRENTLY_ABLE_TO_INSPECT, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
    } else {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_CURRENTLY_NOT_ABLE_TO, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
    }
}
