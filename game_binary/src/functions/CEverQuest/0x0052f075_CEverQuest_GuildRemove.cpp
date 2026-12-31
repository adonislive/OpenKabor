#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"

// 0x0052f075 CEverQuest::GuildRemove

#include <string.h>  // strcpy, strcmp (the real C runtime header)
extern "C" {
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (defined in CEverQuest_data.cpp)
}


#include "StringTable.h"



extern "C" int send_message(int, int, char*, int, int);   // 0x0054e51a


#pragma optimize("y", off)
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // guildRemove, message 0x4119 out
void CEverQuest::GuildRemove(char* targetPlayerName)   // 0x0052f075
{
    char messageBuffer[128];
    guildRemove pkt;   // message 0x4119: remove this player from our guild
    EQ_PC* charInfo = g_pCharInfo;
    int zero = 0;

    if (charInfo->GuildId == -1) {
        dsp_chat(
            (char*)(int)g_pStringTable->getString(STR_GUILD_NOT_MEMBER, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }

    if ((*targetPlayerName == (char)zero && g_pTarget == g_pSelf)
        || strcmp(targetPlayerName, charInfo->Name) == zero) {  // 0x005c6940
        // self path
        if ((char)g_pCharInfo->GuildStatus == 2) {
            dsp_chat(
                (char*)(int)g_pStringTable->getString(STR_YOU_MUST_TRANSFER_LEADERSHIP_OR_DELETE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
            return;
        }
        strcpy(pkt.source, g_pCharInfo->Name);  // 0x005c63c0
        strcpy(pkt.target, g_pCharInfo->Name);  // 0x005c63c0
        pkt.guild = g_pCharInfo->GuildId;
        pkt.level = g_pCharInfo->GuildStatus;
        send_message((int)&g_world, OP_GuildRemove, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
        dsp_chat(
            (char*)(int)g_pStringTable->getString(STR_ATTEMPTING_TO_REMOVE_YOU_FROM_THE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }

    if (g_pCharInfo->GuildStatus < 1) {
        dsp_chat(
            (char*)(int)g_pStringTable->getString(STR_YOU_ARE_NOT_A_GUILD_OFFICER_OR_LEADER_AND_THEREFORE_CANNOT_REMOVE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }

    if (*targetPlayerName == (char)zero) {
        if (g_pTarget == (EQPlayer*)zero || (char)g_pTarget->Type != (char)zero) {
            dsp_chat(
                (char*)(int)g_pStringTable->getString(STR_YOU_MUST_TARGET_A_PLAYER_TO_REMOVE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
            return;
        }
        strcpy(pkt.source, g_pCharInfo->Name);  // 0x005c63c0
        strcpy(pkt.target, g_pTarget->Name);  // 0x005c63c0
        pkt.guild = g_pCharInfo->GuildId;
        pkt.level = g_pCharInfo->GuildStatus;
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_ATTEMPTING_TO_REMOVE_FROM_THE_GUILD), (char*)((send_message((int)&g_world, OP_GuildRemove, (char*)&pkt, sizeof(pkt), 1),   // 0x0054e51a
             g_pTarget->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    } else {
        strcpy(pkt.source, g_pCharInfo->Name);  // 0x005c63c0
        strcpy(pkt.target, targetPlayerName);  // 0x005c63c0
        pkt.guild = g_pCharInfo->GuildId;
        pkt.level = g_pCharInfo->GuildStatus;
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_ATTEMPTING_TO_REMOVE_FROM_THE_GUILD), (char*)((send_message((int)&g_world, OP_GuildRemove, (char*)&pkt, sizeof(pkt), 1),   // 0x0054e51a
             targetPlayerName)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    }
    dsp_chat(messageBuffer, 0x111, 1);
}
#pragma optimize("y", on)
