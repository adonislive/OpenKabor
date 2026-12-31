#include "CVideoModesWnd.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
#include "EQPlayer.h"
// 0x00416070 CConfirmationDialog_ProcessNo
// shared buf + sacrifice struct (prevent merging)

#include <string.h>  // strcpy (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a




#include "CEverQuest.h"


#include "StringTable.h"



#include "CConfirmationDialog.h"
void CConfirmationDialog::ProcessNo(int responseType)   // 0x00416070
{
    int zero = 0;
    sacrificeMsg sacrifice;   // message 0x41EA
    char buf[0x8c];   // one buffer for the messages built below (guildReply 0x4118 at +0x4, guildPeace 0x4193 / 0x4194 at +0x0, translocateMsg 0x4206 at +0x30): the original's frame has them in this one 0x8C-byte slot

    if (responseType < zero) {
        responseType = Category;
    }

    switch (responseType) {
    case 0: {
        guildReply& gi = *(guildReply*)&buf[0x4];   // message 0x4118, in the shared buffer
        strcpy(gi.source, g_pCharInfo->Name);  // 0x005c63c0
        strcpy(gi.target, RequesterName);  // 0x005c63c0
        gi.guild = GuildId;
        gi.status = 5;
        send_message((int)&g_world, OP_GuildInviteAccept, &gi, sizeof(gi), 1);   // 0x0054e51a
        break;
    }
    case 2:
        ResurrectPacket.consent = zero;
        send_message((int)&g_world, OP_RezzAnswer, (char*)&ResurrectPacket, sizeof(ResurrectPacket), 1);   // 0x0054e51a
        break;
    case 8: {
        guildPeace& gp = *(guildPeace*)&buf[0x0];   // message 0x4193, in the shared buffer
        strcpy(gp.target, RequesterName);  // 0x005c63c0
        strcpy(gp.source, g_pCharInfo->Name);  // 0x005c63c0
        gp.warWith = (int)GuildId;
        gp.days = GuildWarData;
        gp.status = -2;
        send_message((int)&g_world, OP_GuildWarAnswer, &gp, sizeof(gp), 1);   // 0x0054e51a
        break;
    }
    case 9: {
        guildPeace& gp = *(guildPeace*)&buf[0x0];   // message 0x4194, in the shared buffer
        strcpy(gp.target, RequesterName);  // 0x005c63c0
        strcpy(gp.source, g_pCharInfo->Name);  // 0x005c63c0
        gp.warWith = (int)GuildId;
        gp.days = GuildWarData;
        gp.status = -2;
        send_message((int)&g_world, OP_GuildPeaceAnswer, &gp, sizeof(gp), 1);   // 0x0054e51a
        break;
    }
    case 0x14: {
        sacrifice.necroID = zero;
        sacrifice.playerID = (int)g_pSelf->SpawnId;
        sacrifice.response = zero;
        send_message((int)&g_world, OP_Sacrifice, (char*)&sacrifice, sizeof(sacrifice), 1);   // 0x0054e51a
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_DECLINED_THE_REQUEST_TO_BE_SACRIFICED, (bool*)(zero))), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        break;
    }
    case 0x19: {
        translocateMsg& transloc = *(translocateMsg*)&buf[0x30];   // message 0x4206, in the shared buffer; only is_ok is set, the other fields go out as they are
        transloc.is_ok = -1;
        send_message((int)&g_world, OP_Translocate, &transloc, sizeof(transloc), 1);   // 0x0054e51a
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_DECLINED_THE_REQUEST_TO_BE_TRANSLOCATED, (bool*)(zero))), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        break;
    }
    case 0x1f:
        g_pVideoModesWnd->RestoreOldMode(); // 0x0043bbe2
        break;
    case 0x20:
        AnswerPacket.status = (char)zero;
        send_message((int)&g_world, OP_Approve, &AnswerPacket, sizeof(AnswerPacket), 1);   // 0x0054e51a
        ResetFocusOnClose(); // 0x0041604b
        break;
    }
}
