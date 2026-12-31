#include <string.h>  // strcpy, strcat (the real C runtime header)
// 0x004f5c8b /lootnodrop
// __cdecl, EBP frame, EBX=zero cache (28 uses)

extern "C" {

    int   __cdecl UTF8_strnicmp(const char*, const char*, int);     // 0x00555db4; UTF8_strnicmp
}


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPlayer.h"

class EQPlayer;   // Mac / PPC parameter type of do_lootnodrop
// 0x004f5c8b
void do_lootnodrop(EQPlayer* playerObject, char* commandArgs)
{
    char chatMessageBuffer[256];
    int zero = 0;
    int comparisonResult = zero;

    if (((int)playerObject) != zero) {
        comparisonResult = (int)playerObject->CharInfo;
    }

    if (g_LootNoDrop > 2 || g_LootNoDrop < 0) {
        g_LootNoDrop = zero;
    }

    if (*commandArgs == 0) {
        if (comparisonResult == zero) return;

        build_token_string_PARAM((char*)(chatMessageBuffer), (int)(STR_USAGE_LOOTNODROP), (char*)(g_pStringTable->getString(STR_ALWAYS, (bool*)(zero))), (char*)(g_pStringTable->getString(STR_SOMETIMES, (bool*)(zero))), (char*)(g_pStringTable->getString(STR_NEVER, (bool*)(zero))), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero)) /* 0x00550efe */ /* 0x00550efe */ /* 0x00550efe */;   // 0x007f9490
        g_pEverQuest->dsp_chat(chatMessageBuffer); // 0x005380fd

        strcpy(chatMessageBuffer,  // 0x005c63c0
            g_pStringTable->getString(STR_YOUR_CURRENT_SETTING, (bool*)(zero))); // 0x007f9490; 0x00550efe

        switch (g_LootNoDrop) {
        case 0:
            strcat(chatMessageBuffer,  // 0x005c63d0
                g_pStringTable->getString(STR_ALWAYS_DISPLAY_LOOT_REQUESTOR_FOR_NO, (bool*)(zero))); // 0x007f9490; 0x00550efe
            break;
        case 1:
            strcat(chatMessageBuffer,  // 0x005c63d0
                g_pStringTable->getString(STR_DISPLAY_LOOT_REQUESTOR_FOR_NO_DROP, (bool*)(zero))); // 0x007f9490; 0x00550efe
            break;
        case 2:
            strcat(chatMessageBuffer,  // 0x005c63d0
                g_pStringTable->getString(STR_NEVER_DISPLAY_REQUESTOR_FOR_LOOTING_NO, (bool*)(zero))); // 0x007f9490; 0x00550efe
            break;
        default:
            chatMessageBuffer[0] = 0;
            break;
        }
    LAB_PRINT:
        g_pEverQuest->dsp_chat(chatMessageBuffer); // 0x005380fd
        return;
    }

    // HAS_ARGS
    strcpy(chatMessageBuffer,  // 0x005c63c0
        g_pStringTable->getString(STR_NEW_SETTING, (bool*)(zero))); // 0x007f9490; 0x00550efe

    if (UTF8_strnicmp(commandArgs,   // 0x00555db4
            g_pStringTable->getString(STR_NEVER, (bool*)(zero)), 4) == 0 // 0x007f9490; 0x00550efe
        || *commandArgs == '2') {
        strcat(chatMessageBuffer,  // 0x005c63d0
            g_pStringTable->getString(STR_NEVER_DISPLAY_REQUESTOR_FOR_LOOTING_NO, (bool*)(zero))); // 0x007f9490; 0x00550efe
        g_LootNoDrop = 2;
    }
    else if (UTF8_strnicmp(commandArgs,   // 0x00555db4
            g_pStringTable->getString(STR_SOMETIMES, (bool*)(zero)), 4) == 0 // 0x007f9490; 0x00550efe
        || *commandArgs == '1') {
        strcat(chatMessageBuffer,  // 0x005c63d0
            g_pStringTable->getString(STR_DISPLAY_LOOT_REQUESTOR_FOR_NO_DROP, (bool*)(zero))); // 0x007f9490; 0x00550efe
        g_LootNoDrop = 1;
    }
    else if (UTF8_strnicmp(commandArgs,   // 0x00555db4
            g_pStringTable->getString(STR_ALWAYS, (bool*)(zero)), 4) == 0 // 0x007f9490; 0x00550efe
        || *commandArgs == '0') {
        strcat(chatMessageBuffer,  // 0x005c63d0
            g_pStringTable->getString(STR_ALWAYS_DISPLAY_LOOT_REQUESTOR_FOR_NO, (bool*)(zero))); // 0x007f9490; 0x00550efe
        g_LootNoDrop = 0;
    }
    else {
        goto LAB_SAVE;
    }
    g_pEverQuest->dsp_chat(chatMessageBuffer); // 0x005380fd
LAB_SAVE:
    g_pEverQuest->saveOptions2(); // 0x00536b25
}
