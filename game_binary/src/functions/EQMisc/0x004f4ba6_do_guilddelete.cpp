#include "CEverQuest.h"
class EQPlayer;   // Mac / PPC parameter type of do_guilddelete
// 0x004f4ba6
void do_guilddelete(EQPlayer*, char*) {
    g_pEverQuest->GuildDelete(); // 0x0052f29f
}
