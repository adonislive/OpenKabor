#include <string.h>  // _strnicmp, strlen (the real C runtime header)
extern int g_0x0061a344; // num_guilds
// 0x0054c56e FindGuildIndexName
// Source shape: i==-1 goes to the shared bail through `break`
//      original: cmp esi,-1; jz bail (backward, reuses bail's or eax,-1). break -> loop-exit -> return -1
#include "Packets.h"   // guild_dat, the guild table's record
extern "C" guild_dat g_0x007f9c90[];   // 0x007f9c90


int __cdecl FindGuildIndexName(char* name)   // 0x0054c56e
{
    if (name == 0)
        return -1;
    if (strlen(name) > 0x1e)  // 0x005c69d0
        return -1;
    guild_dat* g = g_0x007f9c90;   // the guild table, by address; 0x007f9c90
    for (int i = 0; i < g_0x0061a344; i++) {
        if (g[i].active != 0) {
            unsigned int n = strlen(name);  // 0x005c69d0
            if (_strnicmp(g[i].name, name, n) == 0) {  // 0x005d6660
                if (i == -1)
                    break;
                return g[i].faction_num;
            }
        }
    }
    return -1;
}
