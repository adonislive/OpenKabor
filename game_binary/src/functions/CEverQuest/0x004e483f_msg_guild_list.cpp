#include "EQ_PC.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // guildReply, message 0x411E

// 0x004e483f msg_guild_list
#include <string.h>  // strcmp (the real C runtime header)
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

extern "C" void __cdecl msg_guild_list(guildReply* msg)   // 0x004e483f; message 0x411E
{
    char buf[256];
    EQ_PC* charInfo = g_pCharInfo;
    if (charInfo == 0)
        return;
    if (strcmp(charInfo->Name, msg->target) != 0)  // 0x005c6940
        return;
    switch (msg->status) {
    case 0:
        build_token_string_PARAM((char*)(buf), (int)(STR_IS_A_MEMBER_OF_YOUR_GUILD), (char*)(msg->source), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 1:
        build_token_string_PARAM((char*)(buf), (int)(STR_IS_AN_OFFICER_OF_YOUR_GUILD), (char*)(msg->source), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 2:
        build_token_string_PARAM((char*)(buf), (int)(STR_IS_THE_LEADER_OF_YOUR_GUILD), (char*)(msg->source), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    default:
        return;
    }
    g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
}
