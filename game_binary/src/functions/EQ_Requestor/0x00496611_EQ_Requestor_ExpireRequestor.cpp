#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
#include <string.h>  // strcpy (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void send_message(int*, int, void*, int, int);   // 0x0054e51a

#include "CEverQuest.h"





#include "EQ_Requestor.h"
void EQ_Requestor::ExpireRequestor()   // 0x00496611
{
    guildReply   consentMsg;   // message 0x4118
    guildPeace requestorMsg;   // messages 0x416F / 0x4191
    sacrificeMsg sacrificeMsg;   // message 0x41EA

    char requestType = RequestType;

    if (requestType == 0) {
        consentMsg.guild = GuildId;
        strcpy(consentMsg.source, g_pCharInfo->Name);  // 0x005c63c0
        strcpy(consentMsg.target, RequesterName);  // 0x005c63c0
        consentMsg.status = 4;
        send_message(&g_world, OP_GuildInviteAccept, &consentMsg, sizeof(consentMsg), 1);   // 0x0054e51a
        return;
    }
    if (requestType == 2) {
        ResurrectPacket.consent = 0;
        send_message(&g_world, OP_RezzAnswer, (char*)&ResurrectPacket, 0xe4, 1);   // 0x0054e51a
        return;
    }
    if (requestType == 8) {
        strcpy(requestorMsg.target, RequesterName);  // 0x005c63c0
        strcpy(requestorMsg.source, g_pCharInfo->Name);  // 0x005c63c0
        requestorMsg.warWith = -3;
        requestorMsg.status  = 0;
        send_message(&g_world, OP_GuildWar, &requestorMsg, sizeof(requestorMsg), 1);   // 0x0054e51a
    } else if (requestType == 9) {
        strcpy(requestorMsg.target, RequesterName);  // 0x005c63c0
        strcpy(requestorMsg.source, g_pCharInfo->Name);  // 0x005c63c0
        requestorMsg.warWith = -3;
        requestorMsg.status  = 0;
        send_message(&g_world, OP_GuildPeace, &requestorMsg, sizeof(requestorMsg), 1);   // 0x0054e51a
    } else if (requestType == 0x14) {
        sacrificeMsg.necroID    = 0;
        sacrificeMsg.playerID = (unsigned int)g_pSelf->SpawnId;
        sacrificeMsg.response    = 0;
        send_message(&g_world, OP_Sacrifice, &sacrificeMsg, sizeof(sacrificeMsg), 1);   // 0x0054e51a
        g_pEverQuest->dsp_chat("You declined the request to be sacrificed."); // 0x005380fd; 0x00602034
    } else if (requestType != 3) {
        g_pEverQuest->dsp_chat("The time for you to reply to the request has expired."); // 0x005380fd; 0x00601ffc
    }
}
