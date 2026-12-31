#include "CEverQuest.h"
class EQPlayer;   // Mac / PPC parameter type of do_guildstatus
// 0x004f4bb1
void do_guildstatus(EQPlayer* u, char* a) { g_pEverQuest->GuildStatus(a); } // 0x0052f36b
