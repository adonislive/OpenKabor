
// 0x004e45ab msg_guild_added

#include <string.h>  // memcpy (the real C runtime header)
#include "Packets.h"   // guildEntry, message 0x417B
int __cdecl save_guilds(int);   // 0x0054c69b

#include "CDisplay.h"
extern "C" guild_dat g_0x007f9c90[];   // 0x007f9c90

extern "C" void __cdecl msg_guild_added(const guildEntry* msg) {   // 0x004e45ab; message 0x417B
    int guildId = msg->index;
    if (guildId < 0 || guildId >= 0x200) return;
    memcpy(&(g_0x007f9c90)[guildId], &msg->guild, sizeof(guild_dat));   // the guild table, by address  // 0x005c6c50; 0x007f9c90
    save_guilds(-1);   // 0x0054c69b
    g_pDisplay->UpdateNameSprite(0); // 0x004b0b8c
}
