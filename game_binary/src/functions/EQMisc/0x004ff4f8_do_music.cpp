
// 0x004ff4f8 do_music
// Mac __Z8do_musicP8EQPlayerPc, PPC do_music__FP8EQPlayerPc; the command table gives it /music. The old label was
// sub_4ff4f8.
// /command handler with internationalized "off"/"on" subcommands.
// Pattern: each branch duplicates the print() so compiler tail-merges
// the CALL but emits per-path PUSH for the message ID -> 5 PUSH ESI uses
// (zero cache active).

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(char*, char*, char*, char*);   // 0x005e3224 IAT slot for WritePrivateProfileStringA

extern "C" char g_0x005fb6b4;  // "Defaults"

extern "C" int __cdecl UTF8_strnicmp(const char*, const char*, int);  // 0x00555db4; UTF8_strnicmp


#include "StringTable.h"


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_music
// 0x004ff4f8
void do_music(EQPlayer* unused, char* arg)
{
    int zero = 0;

    if (UTF8_strnicmp(arg,   // 0x00555db4
            g_pStringTable->getString(STR_OFF, (bool*)(zero)), 3) == 0) { // 0x007f9490; 0x00550efe
        WritePrivateProfileStringA( // 0x005e3224
            &g_0x005fb6b4, "PlayMusic","FALSE", ".\\eqclient.ini");   // 0x0060dac0; 0x00603da4; 0x005fb6d8
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_MUSIC_WILL_BE_OFF_THE_NEXT, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }
    if (UTF8_strnicmp(arg,   // 0x00555db4
            g_pStringTable->getString(STR_ON, (bool*)(zero)), 2) == 0) { // 0x007f9490; 0x00550efe
        WritePrivateProfileStringA( // 0x005e3224
            &g_0x005fb6b4, "PlayMusic","TRUE", ".\\eqclient.ini");   // 0x0060dac0; 0x00603d60; 0x005fb6d8
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_MUSIC_WILL_BE_ON_THE_NEXT, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }
    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_PLEASE_SPECIFY_MUSIC_ON_OR_MUSIC, (bool*)(zero))); // 0x007f9490; 0x00550efe
}
