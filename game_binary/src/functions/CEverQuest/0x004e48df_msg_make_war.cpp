#include <stdio.h>  // sprintf (the real C runtime header)
#include "Packets.h"   // guildPeace, message 0x4193

// 0x004e48df msg_make_war
// PPC names it, msg_make_war(const guildWar*): our guildPeace is PPC's guildWar (each msg_guild_war takes it, ours
// 0x004e493c), and msg_make_war is PPC's one handler of that record with no function of ours till now. Ours was
// handleRequestDenial. Message 0x4193 (OP_GuildWarAnswer): the answer to a war declaration, denied (-2) or failed (-5).
// cdecl, 1 param: int playerData
// Local buffer char[256] (SUB ESP, 0x100)
// Layout: check -5 (JZ forward), check -2 (JNZ exit), -2 body, JMP common, -5 body, common call
// CEverQuest::dsp_chat 0x00537f99 is a member call on the global at 0x00809478


#include "CEverQuest.h"


extern "C"
void __cdecl msg_make_war(const guildPeace* msg)   // 0x004e48df; message 0x4193
{
    char messageBuffer[256];

    int code = msg->status;
    if (code != -5) {
        if (code != -2)
            return;
        sprintf(messageBuffer, "%s has denied your request for war.", (char*)(msg->source));  // 0x005c5f6c; 0x006094f4
        g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99
    } else {
        g_pEverQuest->dsp_chat("Could not declare war on that target's guild.  Try again.", 0x111, 1); // 0x00537f99; 0x006094b8
    }
}
