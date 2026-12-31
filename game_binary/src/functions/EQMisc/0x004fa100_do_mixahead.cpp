#include "EqSoundManager.h"
// 0x004fa100 /mixahead
// void __cdecl (EQPlayer* unused, char* mixAheadValue)

#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
extern "C" int g_0x007d0260;   // g_soundMixAhead


extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" char strings_MousePointerSpeedMod[];   // 0x0060ca90 (the block; uses below at offsets into it)
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4

class EQPlayer;   // Mac / PPC parameter type of do_mixahead
// 0x004fa100
void do_mixahead(EQPlayer* unused, char* mixAheadValue)
{
    char chatMessageBuffer[256];
    char valueBuffer[16];
    int zero = 0;
    int parsed;

    if (*mixAheadValue != 0) {
        parsed = atoi(mixAheadValue);  // 0x005c67f6
        if (parsed >= 1 && parsed <= 0x64) {
            g_SoundMixAhead = parsed;
            sprintf(valueBuffer, "%d", parsed);  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA(g_0x005fb6b4, strings_MousePointerSpeedMod + 56, valueBuffer, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fb6d8; 0x0060cac8
            g_pEqSoundManager->SetMixAhead(g_SoundMixAhead); // 0x004d6094
            goto LAB_186;
        }
    }
    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_FORMAT_MIXAHEAD_1_100_AMOUNT_OF, (bool*)(zero))); // 0x007f9490; 0x00550efe

LAB_186:
    sprintf(valueBuffer, "%d", g_SoundMixAhead);  // 0x005c5f6c; 0x005fb348
    build_token_string_PARAM((char*)(chatMessageBuffer), (int)(STR_CURRENT_SOUND_MIX_AHEAD_LEVEL), (char*)(valueBuffer), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(chatMessageBuffer); // 0x005380fd
}
