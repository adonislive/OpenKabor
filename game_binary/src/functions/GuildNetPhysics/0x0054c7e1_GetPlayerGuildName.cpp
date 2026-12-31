
// 0x0054c7e1 GetPlayerGuildName
#include "Packets.h"   // guild_dat, the guild table's record
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
extern "C" char g_0x007f9c94[];   // guild_dat::name of the guild table's first record: the link places the table (guild_dat g_0x007f9c90[0x200]) as two
                                   // symbols, g_0x007f9c90 (its first 4 bytes) and g_0x007f9c94 (the rest), and the name readers use the second
int FindGuildIndex(int guildId);   // definer's C++ declaration; 0x0054c5d5

char* __cdecl GetPlayerGuildName(short guildID)   // 0x0054c7e1
{
    int index = FindGuildIndex((int)guildID);   // 0x0054c5d5
    if (index == -1) return (char*)0x61a358;
    // g_0x007f9c94 + offset is guild_dat[index].name. Kept as a byte offset on purpose: through the record (guilds[index].name,
    // or a guild_dat pointer) the function compiles to 39 or 43 bytes instead of 44 (measured)
    int offset = index * sizeof(guild_dat);
    if (*(g_0x007f9c94 + offset)) {
        return g_0x007f9c94 + offset;
    }
    return (char*)0x61a358;
}
