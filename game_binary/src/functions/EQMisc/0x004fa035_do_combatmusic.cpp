#include <string.h>  // strcpy (the real C runtime header)
// 0x004fa035 /combatmusic
// __cdecl (EQPlayer* unused, char* commandArg) -> void

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

extern "C" int  __cdecl UTF8_stricmp(const char*, const char*);   // 0x00555d15


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_CombatMusic
extern "C" char strings_MousePointerSpeedMod[];   // 0x0060ca90 (the block; uses below at offsets into it)
extern "C" char g_0x005fba28[];   // 0x005fba28
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4

class EQPlayer;   // Mac / PPC parameter type of do_combatmusic
// 0x004fa035
void do_combatmusic(EQPlayer* unused, char* commandArg)
{
    char statusBuffer[0x100];
    int zero = 0;

    if (*commandArg != 0) {
        char* offStr = g_pStringTable->getString(STR_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
        if (UTF8_stricmp(commandArg, offStr) == 0) {   // 0x00555d15
 // UTF8_stricmp
            g_CombatMusic = zero;
            WritePrivateProfileStringA(g_0x005fb6b4, strings_MousePointerSpeedMod + 44, g_0x005fba28, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fba28; 0x005fb6d8; 0x0060cabc
        } else {
            g_CombatMusic = 1;
            WritePrivateProfileStringA(g_0x005fb6b4, strings_MousePointerSpeedMod + 44, "1", ".\\eqclient.ini");   // 0x005fb6b4; 0x005fd284; 0x005fb6d8; 0x0060cabc
        }
    } else {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_FORMAT_COMBATMUSIC_ON_OFF_DEFAULT_IS, (bool*)(zero))); // 0x007f9490; 0x00550efe
    }

    char* statusStr;
    if (g_CombatMusic) {
        statusStr = g_pStringTable->getString(STR_COMBAT_MUSIC_IS_NOW_ON, (bool*)(zero)); // 0x007f9490; 0x00550efe
    } else {
        statusStr = g_pStringTable->getString(STR_COMBAT_MUSIC_IS_NOW_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
    }
    strcpy(statusBuffer, statusStr);  // 0x005c63c0
    g_pEverQuest->dsp_chat(statusBuffer); // 0x005380fd
}
