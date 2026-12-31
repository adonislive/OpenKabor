// 0x004ff62d do_rtarget
// Mac __Z10do_rtargetP8EQPlayerPc, PPC do_rtarget__FP8EQPlayerPc; the command table gives it /rtarget. The old label was
// ReplyTarget, Zeal's name for its own call of it (game_functions.h:124), kept as this note.
// __cdecl. dot==0 path has own /target(global) call (global in ESI, pushed
// directly); args & dot+1 share /target(target) in EAX. Calls tail-merge.

#include <string.h>  // strchr (the real C runtime header)
extern "C" char g_0x007ce45c[50][64];   // g_LastTell



#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_LastTell

class EQPlayer;   // Mac / PPC parameter type of do_rtarget and do_target
void __cdecl do_target(EQPlayer* unused_param, char* target_name);   // definer's C++ declaration; 0x004fd9a7
// 0x004ff62d
void do_rtarget(EQPlayer* player, char* args)
{
    char* target;
    if (args != 0 && *args != 0) {
        target = args;
    } else {
        if (g_LastTell[0][0] == 0) {
            char* msg = g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS_COMMAND, 0); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(msg); // 0x005380fd
            return;
        }
        char* dot = strchr(g_LastTell[0], 0x2e);  // 0x005c7cf0
        if (dot == 0) {
            do_target(player, g_LastTell[0]);   // 0x004fd9a7
            return;
        }
        target = dot + 1;
    }
    do_target(player, target);   // 0x004fd9a7
}
