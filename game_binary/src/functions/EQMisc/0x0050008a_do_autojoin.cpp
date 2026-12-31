// 0x0050008a /autojoin
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(char*, char*, char*, char*);     // 0x005e3224 IAT slot for WritePrivateProfileStringA

extern "C" char g_0x005fb6b4;   // "Defaults"

#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_autojoin
// 0x0050008a
void do_autojoin(EQPlayer* unused, char* arg)
{
    if (arg == 0 || *arg == 0) {
        g_pEverQuest->dsp_chat("Usage: /autojoin <channel name>", 0x111, 1); // 0x00537f99; 0x0060dcc4
        g_pEverQuest->dsp_chat("   or  /autojoin <channel name>:<password>", 0x111, 1); // 0x00537f99; 0x0060dc98
        g_pEverQuest->dsp_chat("You can also specify multiple channels using commas (e.g. /autojoin <channel name>,<channel name>).", 0x111, 1); // 0x00537f99; 0x0060dc34
        return;
    }
    WritePrivateProfileStringA( // 0x005e3224
        &g_0x005fb6b4, "ChannelAutoJoin", arg, ".\\eqclient.ini");   // 0x0060dd08; 0x005fb6d8
    g_pEverQuest->dsp_chat("Set channels to be joined at login.", 0x111, 1); // 0x00537f99; 0x0060dce4
}
