#include "EQ_PC.h"
// 0x004f3c09 /raiddisband
#include "CRaid.h"
class EQPlayer;   // Mac / PPC parameter type of do_raiddisband
#include "EQMisc.h"   // g_test_server
// 0x004f3c09
void do_raiddisband(EQPlayer* entity, char*) {
    if ((char)g_pCharInfo->Expansions & 8 || g_test_server) {
        g_RaidInfo.RemoveRaidMember(); // 0x0049e0a6
    }
}
