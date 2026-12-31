#include <stdlib.h>  // _itoa, atoi (the real C runtime header)
// 0x004f9e87 /mousespeed
// __cdecl (EQPlayer* unused, char* speed_value_str) -> void

extern "C" int g_0x00806154;  // itoa number buffer

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

#include "EQMisc.h"
extern "C" {
}


#include "StringTable.h"

#include "CEverQuest.h"
extern "C" char strings_MousePointerSpeedMod[];   // 0x0060ca90
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4

class EQPlayer;   // Mac / PPC parameter type of do_mousespeed
// 0x004f9e87
void do_mousespeed(EQPlayer* unused, char* speed_value_str)
{
    char formatted_message[0x100];

    if (*speed_value_str != 0 && is_number(speed_value_str)) {
        g_MousePointerSpeedMod = atoi(speed_value_str);  // 0x005c67f6
        WritePrivateProfileStringA(g_0x005fb6b4, strings_MousePointerSpeedMod, speed_value_str, ".\\eqclient.ini");   // 0x005fb6b4; 0x0060ca90; 0x005fb6d8
    } else {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_FORMAT_MOUSESPEED_SPEED_MULTIPLIER_0_OR, 0)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_THIS_COMMAND_SPEEDS_UP_THE_MOVEMENT, 0)); // 0x007f9490; 0x00550efe
    }

    build_token_string_PARAM((char*)(formatted_message), (int)(STR_CURRENT_MOUSE_SPEED_MULTIPLIER_IS), (char*)(_itoa(g_MousePointerSpeedMod, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
    g_pEverQuest->dsp_chat(formatted_message); // 0x005380fd
}
