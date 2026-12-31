// 0x004ffa57 do_newui
// Mac __Z8do_newuiP8EQPlayerPc, PPC do_newui__FP8EQPlayerPc; the old label was EQ::_newui (no class EQ in our code), the
// /newui command handler.
#include <string.h>  // strcmp (the real C runtime header)
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, int, const char*);   // 0x005e3218 IAT GetPrivateProfileStringA
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);   // 0x005e3224 IAT WritePrivateProfileStringA
extern "C" int g_0x00799770;  // languageId
extern "C" char g_0x005fb6b4;  // "Defaults"


typedef int (__stdcall *GetPrivProfStrFn)(const char*, const char*, const char*, char*, int, const char*);
typedef int (__stdcall *WritePPSFn)(const char*, const char*, const char*, const char*);


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_LocaleIndex

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_newui
// 0x004ffa57
void do_newui(EQPlayer*, char*)
{
    char buf[32];

    if (g_LocaleIndex != 0)
        return;

    ((GetPrivProfStrFn)((int)GetPrivateProfileStringA))( // 0x005e3218; cast kept on purpose (measured): without it the expression is not a function (C2064)
        &g_0x005fb6b4, "NewUI", "*NULL*", buf, 0x20, ".\\eqclient.ini");   // 0x0060db1c, 0x005fbec0, 0x005fb6d8
    if (buf[0] == '*' || strcmp(buf, "TRUE") != 0) {  // 0x005c6940; 0x00603d60
        ((WritePPSFn)((int)WritePrivateProfileStringA))( // 0x005e3224; cast kept on purpose (measured): without it the expression is not a function (C2064)
            &g_0x005fb6b4, "NewUI", "TRUE", ".\\eqclient.ini");   // 0x0060db1c; 0x00603d60; 0x005fb6d8
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_THE_NEW_USER_INTERFACE_WILL_BE_ON, 0), 0x111, 1); // 0x007f9490; 0x00550efe
    } else {
        ((WritePPSFn)((int)WritePrivateProfileStringA))( // 0x005e3224; cast kept on purpose (measured): without it the expression is not a function (C2064)
            &g_0x005fb6b4, "NewUI", "FALSE", ".\\eqclient.ini");   // 0x0060db1c; 0x00603da4; 0x005fb6d8
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_THE_NEW_USER_INTERFACE_WILL_BE_OFF, 0), 0x111, 1); // 0x007f9490; 0x00550efe
    }
}
#pragma optimize("y", on)
