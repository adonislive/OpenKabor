#include "EQ_PC.h"

// 0x004fb3cd /autosplit


#include "StringTable.h"


#include "CEverQuest.h"

extern "C" int __cdecl UTF8_strnicmp(const char*, const char*, int);  // 0x00555db4; UTF8_strnicmp

class EQPlayer;   // Mac / PPC parameter type of do_autosplit
// 0x004fb3cd
void do_autosplit(EQPlayer* unused_param, char* command_text)
{
    if (UTF8_strnicmp(command_text, g_pStringTable->getString(STR_OFF, 0), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_pCharInfo->IsAutoSplitEnabled = 0;
    }
    else if (UTF8_strnicmp(command_text, g_pStringTable->getString(STR_ON, 0), 2) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_pCharInfo->IsAutoSplitEnabled = 1;
    }
    else {
        g_pCharInfo->IsAutoSplitEnabled = (g_pCharInfo->IsAutoSplitEnabled == 0);
    }

    if (g_pCharInfo->IsAutoSplitEnabled) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_WILL_NOW_AUTOMATICALLY_SPLIT_MONEY_COMMAND, 0), 0x111, 1 // 0x007f9490; 0x00550efe
        );
    } else {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_WILL_NO_LONGER_SPLIT_MONEY_COMMAND, 0), 0x111, 1 // 0x007f9490; 0x00550efe
        );
    }
    g_pEverQuest->ToggleAutoSplit(); // 0x005376af
}
