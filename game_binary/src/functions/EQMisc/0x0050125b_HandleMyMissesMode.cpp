// 0x0050125b HandleMyMissesMode
// A switch with a chat print in each case, joined by tail merging.

extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)
#include "CChatManager.h"


void __cdecl eqlog(const char* msg);   // definer's C++ declaration; 0x005240dc


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

extern "C" void __cdecl HandleMyMissesMode(char* combatMessage, char* attackType, char* targetName, char* sourceName)   // 0x0050125b
{
    char formattedMessage[256];
    int zero = 0;

    if (g_bNewUI == zero)
        return;

    int mode = g_pChatManager->MyMissesMode;   // 0x0063d5d0

    switch (mode) {
    case 0:
        g_pEverQuest->dsp_chat(combatMessage, 0x10b, zero); // 0x00537f99
        break;
    case 1:
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_MISSED_X), targetName, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(formattedMessage, 0x10b, zero); // 0x00537f99
        break;
    case 2:
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_MISS, (bool*)(zero)), // 0x007f9490; 0x00550efe
            0x10b, zero);
        break;
    default:
        goto LAB;
    }

LAB:
    if (is_logging_enabled == 1) {
        eqlog(combatMessage);   // 0x005240dc
    }
}
