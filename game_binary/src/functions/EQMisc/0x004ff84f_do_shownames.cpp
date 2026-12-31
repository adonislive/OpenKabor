// 0x004ff84f /shownames

#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)

extern "C" char g_0x005fb6b4;  // "Defaults"
extern "C" char g_0x005fba28;  // empty string

extern "C" int __cdecl UTF8_strnicmp(const char*, const char*, int);  // 0x00555db4; UTF8_strnicmp

#include "CDisplay.h"
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);  // 0x005e3224 WritePrivateProfileStringA


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // g_ShowNames


class EQPlayer;   // Mac / PPC parameter type of do_shownames
// 0x004ff84f
void do_shownames(EQPlayer* unused, char* commandArgs)
{
    int zero = 0;
    char firstWord[0x40];
    char levelString[0x10];

    g_pEverQuest->GrabFirstWord(commandArgs, firstWord); // 0x00545aae
    if (firstWord[0] != 0) {
        if (UTF8_strnicmp(firstWord, g_pStringTable->getString(STR_OFF, (bool*)(zero)), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_PLAYER_NAMES_ARE_OFF, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            g_pDisplay->TurnCharacterNameSpritesOff(); // 0x004b1471
            g_PCNames = zero;
            WritePrivateProfileStringA(&g_0x005fb6b4, "ShowNamesLevel",&g_0x005fba28, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060dae4
        } else {
            int v = atoi(firstWord);  // 0x005c67f6
            if (v <= zero || v >= 5) {
                v = 4;
            }
            g_ShowNames = v;
            g_pDisplay->TurnCharacterNameSpritesOn(); // 0x004b143b
            g_PCNames = 1;
            sprintf(levelString, "%d", v);  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA(&g_0x005fb6b4, "ShowNamesLevel",levelString, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060dae4
            switch (v) {
            case 1:
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SHOWING_ONLY_FIRST_NAMES, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                break;
            case 2:
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SHOWING_FIRST_AND_LAST_NAMES, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                break;
            case 3:
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SHOWING_FIRST_LAST_AND_GUILD_NAMES, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                break;
            case 4:
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SHOWING_EVERYTHING, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                break;
            }
        }
        g_pEverQuest->saveOptions(); // 0x0053698a
        return;
    }
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_SHOWNAMES_OFF_1_2_3, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
}
