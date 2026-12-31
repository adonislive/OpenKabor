#include "EQ_PC.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x00530b05 CEverQuest_GuildPeace
#include <string.h>  // strcpy (the real C runtime header)
extern "C" void send_message(int, int, void*, int, int);   // 0x0054e51a

#include "CEverQuest.h"

#include "StringTable.h"

#pragma optimize("y", off)
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // guildPeace, message 0x4191 out
void CEverQuest::GuildPeace(char* targetGuildName)   // 0x00530b05
{
    char messageBuffer[256];
    guildPeace pkt;   // message 0x4191: offer peace to this guild
    if (g_pCharInfo->GuildStatus == 2) {
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_HAVE_PETITIONED_FOR_YOUR_GUILDS_TO_MAKE), targetGuildName, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
        strcpy(pkt.target, targetGuildName);  // 0x005c63c0
        strcpy(pkt.source, g_pCharInfo->Name);  // 0x005c63c0
        pkt.warWith = g_pCharInfo->GuildId;
        pkt.days = 0;
        pkt.status = 1;
        send_message((int)&g_world, OP_GuildPeace, &pkt, sizeof(pkt), 1);   // 0x0054e51a
    } else {
        int msg = (int)g_pStringTable->getString(STR_ONLY_A_GUILD_LEADER_MAY_SUE, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat((char*)msg); // 0x005380fd
    }
}
#pragma optimize("y", on)
