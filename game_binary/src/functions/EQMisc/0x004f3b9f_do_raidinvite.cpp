#include "CRaid.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_test_server

// 0x004f3b9f /raidinvite
class EQPlayer;   // Mac / PPC parameter type of do_raidinvite
// 0x004f3b9f
void do_raidinvite(EQPlayer* entity, char*) {
    if ((char)g_pCharInfo->Expansions & 8 || g_test_server) {
        g_RaidInfo.CreateInviteRaid(); // 0x0049dd01
    }
}
