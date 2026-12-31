#include "CRaid.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_test_server

// 0x004f3bc1 do_raiddecline
// Mac (__Z14do_raiddeclineP8EQPlayerPc) and PPC (do_raiddecline__FP8EQPlayerPc) name it as our code does; the label said
// _raiddecline (the slash command /raiddecline).

class EQPlayer;   // Mac / PPC parameter type of do_raiddecline
// 0x004f3bc1
void do_raiddecline(EQPlayer*, char*)
{
    if ((char)g_pCharInfo->Expansions & 0x8 || g_test_server) {
        g_RaidInfo.SendInviteResponse(0); // 0x0049debd
    }
}
