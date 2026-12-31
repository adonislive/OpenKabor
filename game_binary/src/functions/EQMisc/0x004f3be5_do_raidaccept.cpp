#include "CRaid.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_test_server

// 0x004f3be5 do_raidaccept
// Mac (__Z13do_raidacceptP8EQPlayerPc) and PPC (do_raidaccept__FP8EQPlayerPc) name it as our code does; the label said
// _raidaccept (the slash command /raidaccept).

class EQPlayer;   // Mac / PPC parameter type of do_raidaccept
// 0x004f3be5
void do_raidaccept(EQPlayer*, char*)
{
    if ((char)g_pCharInfo->Expansions & 0x8 || g_test_server) {
        g_RaidInfo.SendInviteResponse(1); // 0x0049debd
    }
}
