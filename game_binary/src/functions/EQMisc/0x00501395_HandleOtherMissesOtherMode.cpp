// 0x00501395 HandleOtherMissesOtherMode
// The same form as HandleMyMissesMode 0x0050125b and HandleOtherMissesMeMode 0x005012f8.
// Field 0x1ec, channel 0x118, string 0x3ac1, build_token_string takes sourceName + targetName (params 4 + 3).

extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)
#include "CChatManager.h"


void __cdecl eqlog(const char* msg);   // definer's C++ declaration; 0x005240dc


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

extern "C" void __cdecl HandleOtherMissesOtherMode(char* combatMessage, char* attackType, char* targetName, char* sourceName)   // 0x00501395
{
    char formattedMessage[256];
    int zero = 0;

    if (g_bNewUI == zero)
        return;

    int mode = g_pChatManager->OthersMissesMode;   // 0x0063d5d0

    switch (mode) {
    case 0:
        g_pEverQuest->dsp_chat(combatMessage, 0x118, zero); // 0x00537f99
        break;
    case 1:
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_GENERIC_MISS), sourceName, targetName, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(formattedMessage, 0x118, zero); // 0x00537f99
        break;
    case 2:
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_MISS, (bool*)(zero)), // 0x007f9490; 0x00550efe
            0x118, zero);
        break;
    default:
        goto LAB;
    }

LAB:
    if (is_logging_enabled == 1) {
        eqlog(combatMessage);   // 0x005240dc
    }
}
