// 0x004f60f6 /audiodebug
// On or off, no third state.
// __cdecl(int unused, char* arg). No callee-saves. byte flag at 0x809484.

extern "C" {

    int __cdecl UTF8_strnicmp(const char* s1, const char* s2, int n);  // 0x00555db4; UTF8_strnicmp
}


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // g_AudioDebug

class EQPlayer;   // Mac / PPC parameter type of do_audiodebug
// 0x004f60f6
void do_audiodebug(EQPlayer* unused_param, char* arg)
{
    if (UTF8_strnicmp(arg, g_pStringTable->getString(STR_ON, 0), 2) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_AudioDebug = 1;
        goto ON;
    }
    g_AudioDebug = 0;
    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_AUDIO_DEBUGGING_INFORMATION_TO_FILE_IS_NOW_OFF, 0)); // 0x007f9490; 0x00550efe
    return;
ON:
    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_AUDIO_DEBUGGING_INFORMATION_TO_FILE_IS_NOW_ON, 0)); // 0x007f9490; 0x00550efe
}
