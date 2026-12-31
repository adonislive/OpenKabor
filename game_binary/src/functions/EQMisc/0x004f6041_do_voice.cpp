// 0x004f6041 /voice
// On, off or toggle, with a tail merge.
// __cdecl(int unused, char* arg). callee-saves only ESI (= zero cache).
// Tail merge: ON path inline + RET; OFF path pushes own msg + JMPs into ON's tail.

extern "C" {

    int __cdecl UTF8_strnicmp(const char* s1, const char* s2, int n);  // 0x00555db4; UTF8_strnicmp
}


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // g_Voice

class EQPlayer;   // Mac / PPC parameter type of do_voice
// 0x004f6041
void do_voice(EQPlayer* unused_param, char* arg)
{
    if (UTF8_strnicmp(arg, g_pStringTable->getString(STR_OFF, 0), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_Voice = 0;
        goto ON;
    }
    if (UTF8_strnicmp(arg, g_pStringTable->getString(STR_ON, 0), 2) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_Voice = 1;
        goto OFF;
    }
    g_Voice = 1 - g_Voice;
    if (g_Voice != 0) goto OFF;
ON:
    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_VOICE_RECOGNITION_WILL_BE_OFF_THE, 0)); // 0x007f9490; 0x00550efe
    g_pEverQuest->saveOptions2(); // 0x00536b25
    return;
OFF:
    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_VOICE_RECOGNITION_WILL_BE_ON_THE, 0)); // 0x007f9490; 0x00550efe
    g_pEverQuest->saveOptions2(); // 0x00536b25
}
