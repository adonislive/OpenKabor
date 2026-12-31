extern int g_0x0061a344; // best guess: num_guilds, g_guildCount

// 0x0054c5d5 FindGuildIndex

#include "Packets.h"   // guild_dat, the guild table's record
extern "C" guild_dat g_0x007f9c90[];  // the guild table

int FindGuildIndex(int guildId)   // 0x0054c5d5
{
    int result = -1;
    if (guildId < 0) return result;
    int count = g_0x0061a344;
    int i = 0;
    if (count > 0) {
        guild_dat* g = g_0x007f9c90;
        while (i < count) {
            if (g->active != 0 && g->faction_num == guildId) {
                result = i;
                break;
            }
            i++;
            g++;
        }
    }
    return result;
}
