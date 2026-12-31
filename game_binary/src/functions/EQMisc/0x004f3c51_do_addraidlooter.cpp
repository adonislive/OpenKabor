#include "CRaid.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_test_server

// 0x004f3c51 /addraidlooter
class EQPlayer;   // Mac / PPC parameter type of do_addraidlooter
// 0x004f3c51
void do_addraidlooter(EQPlayer* entity, char*) {
    if ((char)g_pCharInfo->Expansions & 8 || g_test_server) {
        g_RaidInfo.AddRaidLooter(); // 0x0049e1d6
    }
}
