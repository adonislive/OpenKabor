#include "CEverQuest.h"
class EQPlayer;   // Mac / PPC parameter type of do_guildleader
// 0x004f4bc1
void do_guildleader(EQPlayer* u, char* a) { g_pEverQuest->GuildLeader(a); } // 0x0052f49e
