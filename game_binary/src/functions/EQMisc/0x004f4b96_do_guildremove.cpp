
// 0x004f4b96 /guildremove
#include "CEverQuest.h"
class EQPlayer;   // Mac / PPC parameter type of do_guildremove
// 0x004f4b96
void do_guildremove(EQPlayer* entity, char* name) {
    g_pEverQuest->GuildRemove(name); // 0x0052f075
}
