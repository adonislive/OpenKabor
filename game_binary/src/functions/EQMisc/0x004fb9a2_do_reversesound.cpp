// 0x004fb9a2 /reversesound
// __cdecl (EQPlayer* playerContext, char* commandArgs) -> void

extern "C" int __cdecl UTF8_strnicmp(const char*, const char*, int);  // 0x00555db4
extern "C" int __cdecl _strnicmp(const char*, const char*, unsigned int);   // real library name; 0x005d6660


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_ReverseSound

class EQPlayer;   // Mac / PPC parameter type of do_reversesound
// 0x004fb9a2
void do_reversesound(EQPlayer* playerContext, char* commandArgs)
{
    int zero = 0;
    char* msg;

    if (*commandArgs == 0) {
        msg = g_pStringTable->getString(STR_THIS_COMMAND_REVERSES_THE_LEFT_AND, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        msg = g_pStringTable->getString(STR_FORMAT_REVERSESOUND_NORMAL_REVERSE, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        goto check_status;
    }

    if (UTF8_strnicmp(commandArgs, g_pStringTable->getString(STR_NORMAL_COMMAND, (bool*)(zero)), 4) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
 // UTF8_strnicmp
        g_ReverseSound = zero;
        goto print_normal;
    }

    if (_strnicmp(commandArgs, g_pStringTable->getString(STR_REVERSE, (bool*)(zero)), 3) == 0) { // 0x007f9490; 0x00550efe // g_strnicmp
        g_ReverseSound = 1;
    }

check_status:  // fba67
    if (g_ReverseSound == 1) {
        msg = g_pStringTable->getString(STR_THE_LEFT_AND_RIGHT_SOUND_CHANNELS_ARE_CURRENTLY_REVERSED, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        g_pEverQuest->saveOptions2(); // 0x00536b25
        return;
    }

print_normal:  // fba11
    msg = g_pStringTable->getString(STR_THE_LEFT_AND_RIGHT_SOUND_CHANNELS_ARE_CURRENTLY_NORMAL, (bool*)(zero)); // 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat(msg); // 0x005380fd
    g_pEverQuest->saveOptions2(); // 0x00536b25
}
