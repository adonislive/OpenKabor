// 0x004fdc50 do_invwinlabels
// Mac __Z15do_invwinlabelsP8EQPlayerPc, PPC do_invwinlabels__FP8EQPlayerPc; the command table gives it /invwinlabels. The
// old label said "/tracksort - toggleable slash command" (/tracksort is do_tracksort 0x004f98b1).

#include <string.h>  // _strnicmp (the real C runtime header)
extern "C" char g_0x005fb6b4;


#include "CEverQuest.h"
#include "EQMisc.h"   // g_InvWinLabels

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA

class EQPlayer;   // Mac / PPC parameter type of do_invwinlabels
// 0x004fdc50
void do_invwinlabels(EQPlayer* unused, char* arg)
{
    if (_strnicmp(arg, "off", 3) == 0) {  // 0x005d6660; 0x005fb3a0
        g_InvWinLabels = 0;
    } else if (_strnicmp(arg, "on", 2) == 0) {  // 0x005d6660; 0x006016e4
        g_InvWinLabels = 1;
        goto on_lbl;
    } else {
        g_InvWinLabels = (g_InvWinLabels != 1);
        if (g_InvWinLabels == 1) goto on_lbl;
    }
    g_pEverQuest->dsp_chat("Inventory Window Labels *OFF*", 0x111, 1); // 0x00537f99; 0x0060cdcc
    WritePrivateProfileStringA(&g_0x005fb6b4, "InvWinLabels", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060cdbc; 0x00603da4
    return;
on_lbl:
    g_pEverQuest->dsp_chat("Inventory Window Labels *ON*", 0x111, 1); // 0x00537f99; 0x0060cd9c
    WritePrivateProfileStringA(&g_0x005fb6b4, "InvWinLabels", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060cdbc; 0x00603d60
}
