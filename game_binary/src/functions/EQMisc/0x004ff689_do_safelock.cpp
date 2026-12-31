// 0x004ff689 /safelock
// __cdecl, 2 stack params (player, args). ESI=args, EBX=zero cache (callee-save).
// No merge var: each leaf prints getString(id,0) inline; shared call tail-merges.

#include <string.h>  // strcpy, strlen (the real C runtime header)

extern "C" int  __cdecl UTF8_stricmp(char* a, char* b);          // 0x00555d15; UTF8_stricmp


#include "StringTable.h"
  // getString
#include "CEverQuest.h"
#include "EQMisc.h"   // g_SafelockPassword

class EQPlayer;   // Mac / PPC parameter type of do_safelock
// 0x004ff689
void do_safelock(EQPlayer* player, char* args)
{
    if (*args == 0) {
        if (g_SafelockPassword[0] != 0) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_INTERFACE_LOCKED_PLEASE_USE_SAFELOCK_TO, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        } else {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_SAFELOCK_PASSWORD, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THIS_COMMAND_LOCKS_THE_EVERQUEST_INTERFACE, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        }
    } else {
        if (g_SafelockPassword[0] != 0) {
            if (UTF8_stricmp(args, g_SafelockPassword) == 0) {   // 0x00555d15
                g_SafelockPassword[0] = 0;
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_INTERFACE_UNLOCKED, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            } else {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_INCORRECT_PASSWORD, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            }
        } else {
            if (strlen(args) < 0x20) {  // 0x005c69d0
                strcpy(g_SafelockPassword, args);  // 0x005c63c0
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_INTERFACE_LOCKED_PLEASE_USE_SAFELOCK_FOLLOWED, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            } else {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THE_PASSWORD_YOU_SUPPLIED_IS_TOO, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            }
        }
    }
}
