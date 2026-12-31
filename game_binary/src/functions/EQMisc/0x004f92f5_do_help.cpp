#include <stdio.h>  // sprintf (the real C runtime header)
// 0x004f92f5 /help
// __cdecl void(EQPlayer* unused, char* helpCategory)
// 5 stricmp dispatch (1..4,6) then either iterate cmd list or print 6 strings

#pragma optimize("gs", on)
#pragma optimize("y", off)

extern "C" int   __cdecl UTF8_stricmp(const char* a, const char* b);        // 0x00555d15; UTF8_stricmp


#include "StringTable.h"


#include "CEverQuest.h"

#include "EQMisc.h"   // GameCommand, g_CommandList
extern "C" char* __cdecl GetCommandString(const GameCommand* entry);   // 0x0050230c

class EQPlayer;   // Mac / PPC parameter type of do_help
// 0x004f92f5
void do_help(EQPlayer* unused, char* helpCategory)
{
    int zero = 0;
    char formattedOutput[256];

    if (UTF8_stricmp(helpCategory,   // 0x00555d15
            g_pStringTable->getString(STR_NORMAL_COMMAND, (bool*)(zero))) == 0) { // 0x007f9490; 0x00550efe
        helpCategory = (char*)1;
    } else if (UTF8_stricmp(helpCategory,   // 0x00555d15
            g_pStringTable->getString(STR_EMOTE, (bool*)(zero))) == 0) { // 0x007f9490; 0x00550efe
        helpCategory = (char*)2;
    } else if (UTF8_stricmp(helpCategory,   // 0x00555d15
            g_pStringTable->getString(STR_GUILD, (bool*)(zero))) == 0) { // 0x007f9490; 0x00550efe
        helpCategory = (char*)3;
    } else if (UTF8_stricmp(helpCategory,   // 0x00555d15
            g_pStringTable->getString(STR_VOICE, (bool*)(zero))) == 0) { // 0x007f9490; 0x00550efe
        helpCategory = (char*)4;
    } else if (UTF8_stricmp(helpCategory,   // 0x00555d15
            g_pStringTable->getString(STR_CHAT_HELP, (bool*)(zero))) == 0) { // 0x007f9490; 0x00550efe
        helpCategory = (char*)6;
    } else {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_FORMAT_HELP_CLASS_WHERE_CLASS_IS, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_NORMAL_WILL_DISPLAY_A_LIST_OF, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_EMOTE_WILL_DISPLAY_A_LIST_OF, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_GUILD_WILL_DISPLAY_A_LIST_OF, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_VOICE_WILL_DISPLAY_A_LIST_OF, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_CHAT_WILL_DISPLAY_A_LIST_OF, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }

    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_LIST_OF_COMMANDS, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat((char*)("--------------------------------------------------------------------------------"), 0x111, 1); // 0x00537f99; 0x0060c9e8

    GameCommand* cmd = g_CommandList;
    do {
        if ((int)cmd->category == (int)helpCategory) {
            sprintf(formattedOutput, "  %s",  // 0x005c5f6c; 0x0060c9e0
                         GetCommandString(cmd));   // 0x0050230c
            g_pEverQuest->dsp_chat(formattedOutput, 0x111, 1); // 0x00537f99
        }
        cmd++;
    } while ((int)cmd < (int)&g_CommandList[278]);
}
