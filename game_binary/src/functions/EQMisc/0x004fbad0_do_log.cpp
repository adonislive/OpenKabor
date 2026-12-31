// 0x004fbad0 /log
// Split as do_autosplit 0x004fb3cd is: set g, then if (g) for the message.


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // is_logging_enabled

extern "C" int __cdecl UTF8_strnicmp(const char*, const char*, int);   // 0x00555db4

class EQPlayer;   // Mac / PPC parameter type of do_log
// 0x004fbad0
void do_log(EQPlayer* unused_param, char* command_text)
{
    if (UTF8_strnicmp(command_text, g_pStringTable->getString(STR_OFF, 0), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        is_logging_enabled = 0;
    }
    else if (UTF8_strnicmp(command_text, g_pStringTable->getString(STR_ON, 0), 2) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        is_logging_enabled = 1;
    }
    else {
        is_logging_enabled = 1 - is_logging_enabled;
    }

    if (is_logging_enabled) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_LOGGING_TO_EQLOG_TXT_IS_NOW_ON, 0), 0x111, 1 // 0x007f9490; 0x00550efe
        );
    } else {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_LOGGING_TO_EQLOG_TXT_IS_NOW_OFF, 0), 0x111, 1 // 0x007f9490; 0x00550efe
        );
    }
}
