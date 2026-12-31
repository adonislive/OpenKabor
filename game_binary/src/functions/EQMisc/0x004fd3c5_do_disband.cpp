
// 0x004fd3c5 /disband
#include "CEverQuest.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb
class EQPlayer;   // Mac / PPC parameter type of do_disband
// 0x004fd3c5
void do_disband(EQPlayer* entity, char*) {
    if (allowslashcommand()) {
        g_pEverQuest->Disband(); // 0x00530829
    }
}
