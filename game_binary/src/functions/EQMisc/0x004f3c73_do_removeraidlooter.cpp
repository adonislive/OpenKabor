#include "CRaid.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_test_server

// 0x004f3c73 /removeraidlooter
class EQPlayer;   // Mac / PPC parameter type of do_removeraidlooter
// 0x004f3c73
void do_removeraidlooter(EQPlayer* entity, char*) {
    if ((char)g_pCharInfo->Expansions & 8 || g_test_server) {
        g_RaidInfo.RemoveRaidLooter(); // 0x0049e26f
    }
}
