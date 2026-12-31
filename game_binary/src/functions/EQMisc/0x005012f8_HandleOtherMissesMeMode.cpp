// 0x005012f8 HandleOtherMissesMeMode
// The same form as HandleMyMissesMode 0x0050125b, with other offsets.
// Field 0x1e4, channel 0x10c, string 0x3ac0, attackType is 4th param.

extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)
#include "CChatManager.h"


void __cdecl eqlog(const char* msg);   // definer's C++ declaration; 0x005240dc


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

extern "C" void __cdecl HandleOtherMissesMeMode(char* combatMessage, char* p2, char* p3, char* attackType)   // 0x005012f8
{
    char formattedMessage[256];
    int zero = 0;

    if (g_bNewUI == zero)
        return;

    int mode = g_pChatManager->OtherMissesMeMode;   // 0x0063d5d0

    switch (mode) {
    case 0:
        g_pEverQuest->dsp_chat(combatMessage, 0x10c, zero); // 0x00537f99
        break;
    case 1:
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_X_MISSED), attackType, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(formattedMessage, 0x10c, zero); // 0x00537f99
        break;
    case 2:
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_MISS, (bool*)(zero)), // 0x007f9490; 0x00550efe
            0x10c, zero);
        break;
    default:
        goto LAB;
    }

LAB:
    if (is_logging_enabled == 1) {
        eqlog(combatMessage);   // 0x005240dc
    }
}
