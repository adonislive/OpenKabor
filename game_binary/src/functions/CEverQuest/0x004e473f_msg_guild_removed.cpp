#include "EQ_PC.h"
#include "Packets.h"   // pcGuildMsg, message 0x4127

// 0x004e473f msg_guild_removed
// PPC's name in this slot (PPC's names run in our code's order, reversed: between msg_surname 0x004e46d5 and
// msg_fwater_update, our msg_stamina 0x004e47a2) is msg_guild_exists(const guildExists*); Mac's table gives guildExists
// {int guild; int exists;}, our pcGuildMsg {guild, status}. Ours is kept: it says what the handler does (when the message says
// the player's guild no longer exists, it clears GuildId and GuildStatus and says the guild was disbanded); PPC's names only
// the message.


#include "StringTable.h"
#include "CDisplay.h"

#include "CEverQuest.h"

extern "C" void __cdecl msg_guild_removed(const pcGuildMsg* msg) {   // 0x004e473f; message 0x4127
    EQ_PC* charInfo = g_pCharInfo;
    if (!charInfo) return;
    short* guildIdPtr = &charInfo->GuildId;
    if ((int)*guildIdPtr != msg->guild) return;
    if (msg->status != 0) return;
    *guildIdPtr = -1;
    g_pCharInfo->GuildStatus = 0;
    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOUR_GUILD_HAS_BEEN_DISBANDED_YOU, 0)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    g_pDisplay->UpdateNameSprite(0); // 0x004b0b8c
}
