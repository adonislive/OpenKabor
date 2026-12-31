#include "EQ_PC.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x00530a45 CEverQuest_GuildWar
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern "C" void send_message(int, int, void*, int, int);   // 0x0054e51a

#include "CEverQuest.h"
#pragma optimize("y", off)
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // guildPeace, message 0x416F out
extern "C" char g_0x00806154[];   // 0x00806154
void CEverQuest::GuildWar(char* targetGuildName, int warDuration)   // 0x00530a45
{
    char messageBuffer[256];
    guildPeace pkt;   // message 0x416F: declare war on this guild for warDuration days
    strcpy(pkt.target, targetGuildName);  // 0x005c63c0
    strcpy(pkt.source, g_pCharInfo->Name);  // 0x005c63c0
    pkt.warWith = g_pCharInfo->GuildId;
    pkt.status = 1;
    pkt.days = warDuration;
    send_message((int)&g_world, OP_GuildWar, &pkt, sizeof(pkt), 1);   // 0x0054e51a
    if (warDuration != 0 && g_pCharInfo->GuildStatus == 2) {
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_HAVE_PETITIONED_FOR_YOUR_GUILDS_TO_GO), targetGuildName, (char*)(_itoa(warDuration, g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;   // 0x00806154
        g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
    }
}
#pragma optimize("y", on)
