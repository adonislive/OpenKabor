#include "EQ_Requestor.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "Packets.h"   // guildPeace, messages 0x4191 in and 0x4194 out
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "CDisplay.h"
#include <string.h>  // strcpy (the real C runtime header)
#include "CConfirmationDialog.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQ_PC.h"
extern "C" guild_dat g_0x007f9c90[];   // 0x007f9c90

// 0x004e4b09 msg_guild_peace

extern "C" {
    extern unsigned char g_0x008092d8;   // ui mode flag (defined in CEverQuest_data.cpp)

void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a; SendMsg
}




extern "C" void __cdecl msg_guild_peace(guildPeace* msg)   // 0x004e4b09; message 0x4191
{
    char confirmationMessage[512];
    guildPeace packet;

    if (msg->status == 0)
        return;
    if ((char)g_pCharInfo->GuildStatus != 2)
        return;

    char* requestingGuildName = msg->source;
    int guildIdx = msg->warWith;
    build_token_string_PARAM((char*)(confirmationMessage), (int)(STR_LEADER_OF_THE_GUILD_WISHES_TO_MAKE), requestingGuildName, (g_0x007f9c90)[guildIdx].name, 0, 0, 0, 0, 0, 0, 0);   // 0x007f9c90

    if (g_bNewUI != 0) {
        if (g_pConfirmationDialog->Activated == 0) {   // 0x0063d5d4
            g_pConfirmationDialog->GuildWarData = msg->days;   // 0x0063d5d4
            g_pConfirmationDialog->GuildId = (short)msg->warWith;   // 0x0063d5d4
            strcpy((char*)&g_pConfirmationDialog->RequesterName, requestingGuildName);  // 0x0063d5d4; 0x005c63c0
            g_pConfirmationDialog->Activate(9, 10000, confirmationMessage); // 0x0063d5d4; 0x00415a80
            return;
        }
    } else {
        if (g_pRequestor != 0 && g_pRequestor->Active == 0) {
            g_pRequestor->RequestType = 9;
            g_pRequestor->Activate();
            g_pRequestor->GuildWarData = msg->days;
            g_pRequestor->GuildId = (short)msg->warWith;
            strcpy(g_pRequestor->RequesterName, requestingGuildName);  // 0x005c63c0
            strcpy(g_pRequestor->Message, confirmationMessage);  // 0x005c63c0
            g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs + 10000;
            return;
        }
    }

    strcpy(packet.target, requestingGuildName);  // 0x005c63c0
    strcpy(packet.source, msg->target);  // 0x005c63c0
    packet.warWith = msg->warWith;
    packet.days = msg->days;
    packet.status = -2;
    send_message((int)&g_world, OP_GuildPeaceAnswer, &packet, 0x8c, 1);   // 0x0054e51a
}
