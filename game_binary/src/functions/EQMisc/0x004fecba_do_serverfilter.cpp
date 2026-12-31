// 0x004fecba do_serverfilter
// Mac __Z15do_serverfilterP8EQPlayerPc, PPC do_serverfilter__FP8EQPlayerPc; the old label was EQ::_serverfilter (no class
// EQ in our code), the /serverfilter command handler.
#include <string.h>  // _strnicmp (the real C runtime header)
#include "EQMisc.h"   // g_ServerFilter
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);   // 0x005e3224 WritePrivateProfileStringA via IAT


#include "CEverQuest.h"
extern "C" char strings_ThisCommandWillPreventYouFromReceivingSp[];   // 0x0060d8d8
extern "C" char g_0x005fba28[];   // 0x005fba28
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4

class EQPlayer;   // Mac / PPC parameter type of do_serverfilter
// 0x004fecba
void do_serverfilter(EQPlayer* unused_param, char* command_string)
{
    while (1) {
        if (_strnicmp(command_string, "off", 3) == 0) {  // 0x005d6660; 0x005fb3a0
            g_ServerFilter = 0;
            g_pEverQuest->dsp_chat(strings_ThisCommandWillPreventYouFromReceivingSp + 336, 0x111, 1); // 0x00537f99; 0x0060da28
            WritePrivateProfileStringA(g_0x005fb6b4, strings_ThisCommandWillPreventYouFromReceivingSp + 320, g_0x005fba28, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6b4; 0x005fba28; 0x005fb6d8; 0x0060da18
            break;
        }
        if (_strnicmp(command_string, "on", 2) == 0) {  // 0x005d6660; 0x006016e4
            g_ServerFilter = 1;
            g_pEverQuest->dsp_chat(strings_ThisCommandWillPreventYouFromReceivingSp + 284, 0x111, 1); // 0x00537f99; 0x0060d9f4
            WritePrivateProfileStringA(g_0x005fb6b4, strings_ThisCommandWillPreventYouFromReceivingSp + 320, "1", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6b4; 0x005fd284; 0x005fb6d8; 0x0060da18
            goto snd;
        }
        g_pEverQuest->dsp_chat(strings_ThisCommandWillPreventYouFromReceivingSp + 252); // 0x005380fd; 0x0060d9d4
        g_pEverQuest->dsp_chat(strings_ThisCommandWillPreventYouFromReceivingSp, 0xd, 1); // 0x00537f99; 0x0060d8d8
        return;
    }
snd:
    g_pEverQuest->send_update_filters(); // 0x00536c36
}
