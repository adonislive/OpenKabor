#include <string.h>  // strcpy, memset (the real C runtime header)
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x0049e9b3 CRaid_SendRaidMsg
// MMOBUGS's list (EQClasses.cpp:3323, same signature) names it; Mac's and PPC's strings have no name for it. Ours was
// RaidInvite. It fills message 0x425F with a raid command, two names and a value and sends it; seven CRaid functions
// call it, each with its own command.
extern "C" void send_message(int, int, char*, int, int);   // 0x0054e51a
#include "CRaid.h"
void CRaid::SendRaidMsg(int commandType, char* senderName, char* targetName, int optionFlag)   // 0x0049e9b3
{
    RaidGeneral_Struct packet;   // message 0x425F
    memset(&packet, 0, sizeof(packet));  // 0x005c6810
    strcpy(packet.player_name, senderName);  // 0x005c63c0
    strcpy(packet.leader_name, targetName);  // 0x005c63c0
    packet.action = commandType;
    packet.parameter = optionFlag;
    send_message((int)&g_world, OP_RaidInvite, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
}
