#include "CRaid.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_test_server

// 0x004f3c95 do_rsay
// Mac (__Z7do_rsayP8EQPlayerPc) and PPC (do_rsay__FP8EQPlayerPc) name it as our code does; the label said _rsay (the slash
// command /rsay).

class EQPlayer;   // Mac / PPC parameter type of do_rsay
// 0x004f3c95
void do_rsay(EQPlayer* unused, char* msg)
{
    if ((char)g_pCharInfo->Expansions & 0x8 || g_test_server) {
        g_RaidInfo.SendRaidChat(msg); // 0x0049e2e8
    }
}
