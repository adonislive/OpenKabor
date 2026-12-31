#include "EQ_PC.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x00799784; // campExitCode
extern "C" int g_0x007d0254; // actionInProgress; C, decided for this address
// 0x00496acd EQ_Requestor_ProcessButton
// Mac (__ZN12EQ_Requestor13ProcessButtonEss) and PPC (ProcessButton__12EQ_RequestorFss) name it as our code does,
// EQ_Requestor's slot-0 override; the file and label were ours, CConfirmationDialog_ProcessConfirmation, in
// CConfirmationDialog's folder.

#include "EQ_Main.h"
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "Packets.h"   // the message records this file sends
extern "C" loot_msg g_0x0063b358;   // a copy of the last loot request sent (message 0x40A0); declared as loot_msg in EQ_Main::ProcessButton too

extern "C" void  __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a; send_message



#include "CEverQuest.h"


#include "EQ_Requestor.h"

#include "CConfirmationDialog.h"
#include "EQMisc.h"   // g_WaitingForServerAck
// 0x00496acd
void EQ_Requestor::ProcessButton(short isSpecialMode, short responseType)   // 0x00496acd (EQ_Requestor vtable 0x005e7960 slot 0)
{
    int zero = 0;
    char messageBuffer[512];
    guildReply gi;   // message 0x4118: the answer to a guild invite
    guildPeace gp;   // messages 0x4193 / 0x4194

    if (MouseDown != zero) {
        if ((unsigned short)isSpecialMode != zero)
            return;
        PressedButton = (short)(unsigned short)responseType;
        return;
    }

    if ((unsigned short)responseType == zero) {
        unsigned char cv = RequestType;
        if (cv == 0) {
            strcpy(gi.source, g_pCharInfo->Name);  // 0x005c63c0
            strcpy(gi.target, RequesterName);  // 0x005c63c0
            gi.guild = GuildId;
            gi.status = GuildRank;
            send_message((int)&g_world, OP_GuildInviteAccept, (char*)&gi, sizeof(gi), 1);   // 0x0054e51a
        } else if (cv == 1) {
            g_pEverQuest->dsp_chat("You are now player kill and follow the ways of Discord.", 0xd, 1); // 0x00537f99; 0x00602194
            send_message((int)&g_world, OP_BecomePK, (char*)0, 0, 1);   // 0x0054e51a
        } else if (cv == 2) {
            ResurrectPacket.consent = 1;
            send_message((int)&g_world, OP_RezzAnswer, (char*)&ResurrectPacket, 0xe4, 1);   // 0x0054e51a
        } else if (cv == 4) {
            g_pCharInfo->BindZoneId[0] = g_pCharInfo->ZoneId;
            g_pCharInfo->BindY[0] = g_pSelf->Y;
            g_pCharInfo->BindX[0] = g_pSelf->X;
            g_pCharInfo->BindZ[0] = g_pSelf->Z;
            g_pEverQuest->dsp_chat("You have been bound to this city.", 4, 1); // 0x00537f99; 0x00602170
            send_message((int)&g_world, OP_Damage, &PendingHit, sizeof(PendingHit), 1);   // 0x0054e51a
            g_pEverQuest->ReportSuccessfulHit(&PendingHit, 1, 0); // 0x005297d2
            g_0x00799784 = 7;
            g_pEverQuest->SavePC(0, 1, 0x18); // 0x00535eca
        } else if (cv == 5) {
            g_pCharInfo->DestroyHeldItemOrMoney(); // 0x004d0d88
        } else if (cv == 8) {
            strcpy(gp.target, RequesterName);  // 0x005c63c0
            strcpy(gp.source, g_pCharInfo->Name);  // 0x005c63c0
            gp.warWith = GuildId;
            gp.days = GuildWarData;
            gp.status = 0;
            send_message((int)&g_world, OP_GuildWarAnswer, (char*)&gp, sizeof(gp), 1);   // 0x0054e51a
        } else if (cv == 9) {
            strcpy(gp.target, RequesterName);  // 0x005c63c0
            strcpy(gp.source, g_pCharInfo->Name);  // 0x005c63c0
            gp.warWith = GuildId;
            gp.days = GuildWarData;
            gp.status = 0;
            send_message((int)&g_world, OP_GuildPeaceAnswer, (char*)&gp, sizeof(gp), 1);   // 0x0054e51a
        } else if (cv == 0xa) {
            newSurname surname;   // message 0x41C4
            strcpy(surname.name, g_pCharInfo->Name);  // 0x005c63c0
            surname.status = 0;
            strcpy(surname.lastName, Surname);  // 0x005c63c0
            send_message((int)&g_world, OP_Surname, (char*)&surname, sizeof(surname), 1);   // 0x0054e51a
            g_pEverQuest->dsp_chat("Submitting surname to server for approval check...", 0xf, 1); // 0x00537f99; 0x0060213c
        } else if (cv == 0xb) {
            setLevel setlvl;   // message 0x41C2
            setlvl.spawn_id = GmTargetId;
            setlvl.level = GmTargetLevel;
            send_message((int)&g_world, OP_SetLevel, (char*)&setlvl, sizeof(setlvl), 1);   // 0x0054e51a
            sprintf(messageBuffer, "Setting target level to %4.2f", (double)setlvl.level);  // 0x005c5f6c; 0x0060211c
            g_pEverQuest->dsp_chat(messageBuffer, 0xf, 1); // 0x00537f99
        } else if (cv == 0xc) {
            dingMsg buff;   // message 0x40D2; the 4-byte packet (VC6 homes it in the dead isSpecialMode slot, [ebp+8])
            buff.spawn_id = GmTargetId;
            buff.level = (unsigned char)GmBuffLevel;
            send_message((int)&g_world, OP_Ding, (char*)&buff, sizeof(buff), 1);   // 0x0054e51a
            sprintf(messageBuffer, "Buffing up target to level %d.", GmBuffLevel);  // 0x005c5f6c; 0x006020fc
            g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
        } else if (cv == 0xd) {
            doPlayer gmkill;   // message 0x406C
            strcpy(gmkill.target, TargetName);  // 0x005c63c0
            strcpy(gmkill.source, KillerName);  // 0x005c63c0
            send_message((int)&g_world, OP_GMKill, (char*)&gmkill, sizeof(gmkill), 1);   // 0x0054e51a
            sprintf(messageBuffer, "Killing %s.", TargetName);  // 0x005c5f6c; 0x006020f0
            g_pEverQuest->dsp_chat(messageBuffer, 0xd, 1); // 0x00537f99
        } else if (cv == 0x14) {
            sacrificeMsg sacrifice;   // message 0x41EA
            sacrifice.necroID = zero;
            sacrifice.playerID = g_pSelf->SpawnId;
            sacrifice.response = 1;
            send_message((int)&g_world, OP_Sacrifice, (char*)&sacrifice, sizeof(sacrifice), 1);   // 0x0054e51a
            g_pEverQuest->dsp_chat("You agreed to be sacrificed.", 0x111, 1); // 0x00537f99; 0x006020d0
        } else if (cv == 0x15) {
            g_pEverQuest->DropHeldItemOnGround(zero); // 0x00530d7e
        } else if (cv == 0x16) {
            g_pEQMain->LootReady = zero;
            ++g_WaitingForServerAck;
            send_message((int)&g_world, OP_LootItem, &g_0x0063b358, sizeof(g_0x0063b358), 1);   // 0x0054e51a
        } else if (cv == 0x17) {
            send_message((int)&g_world, OP_GuildDelete, &g_pCharInfo->GuildId, 2, 1);   // 0x0054e51a
            g_pEverQuest->dsp_chat("Your guild has been disbanded!  All members will be removed.", 0x111, 1); // 0x00537f99; 0x00602090
        } else if (cv == 0x19) {
            translocateMsg transloc;   // message 0x4206: only is_ok is set; the other fields go out as they are on the stack
            transloc.is_ok = 1;
            send_message((int)&g_world, OP_Translocate, (char*)&transloc, sizeof(transloc), 1);   // 0x0054e51a
        } else if (cv == 0x1a) {
            g_pEverQuest->DropHeldMoneyOnGround(zero); // 0x005313b3
        }
        Deactivate(0);   // slot 4: clear the dialog
    }

    if ((unsigned short)responseType != 1)
        return;

    {
        unsigned char cv = RequestType;
        if (cv == 0) {
            strcpy(gi.source, g_pCharInfo->Name);  // 0x005c63c0
            strcpy(gi.target, RequesterName);  // 0x005c63c0
            gi.guild = GuildId;
            gi.status = 5;
            send_message((int)&g_world, OP_GuildInviteAccept, (char*)&gi, sizeof(gi), 1);   // 0x0054e51a
        } else if (cv == 2) {
            ResurrectPacket.consent = 0;
            send_message((int)&g_world, OP_RezzAnswer, (char*)&ResurrectPacket, 0xe4, 1);   // 0x0054e51a
        } else if (cv == 8) {
            strcpy(gp.target, RequesterName);  // 0x005c63c0
            strcpy(gp.source, g_pCharInfo->Name);  // 0x005c63c0
            gp.warWith = GuildId;
            gp.days = GuildWarData;
            gp.status = -2;
            send_message((int)&g_world, OP_GuildWarAnswer, (char*)&gp, sizeof(gp), 1);   // 0x0054e51a
        } else if (cv == 9) {
            strcpy(gp.target, RequesterName);  // 0x005c63c0
            strcpy(gp.source, g_pCharInfo->Name);  // 0x005c63c0
            gp.warWith = GuildId;
            gp.days = GuildWarData;
            gp.status = -2;
            send_message((int)&g_world, OP_GuildPeaceAnswer, (char*)&gp, sizeof(gp), 1);   // 0x0054e51a
        } else if (cv == 0x14) {
            sacrificeMsg sacrifice;   // message 0x41EA
            sacrifice.necroID = 0;
            sacrifice.playerID = g_pSelf->SpawnId;
            sacrifice.response = 0;
            send_message((int)&g_world, OP_Sacrifice, (char*)&sacrifice, sizeof(sacrifice), 1);   // 0x0054e51a
            g_pEverQuest->dsp_chat("You declined the request to be sacrificed.", 0x111, 1); // 0x00537f99; 0x00602034
        } else if (cv == 0x16) {
        } else if (cv == 0x19) {
            translocateMsg transloc;   // message 0x4206: only is_ok is set; the other fields go out as they are on the stack
            transloc.is_ok = -1;
            send_message((int)&g_world, OP_Translocate, (char*)&transloc, sizeof(transloc), 1);   // 0x0054e51a
            g_pEverQuest->dsp_chat("You declined the request to be translocated.", 0x111, 1); // 0x00537f99; 0x00602060
        }
    }
    Deactivate(0);   // slot 4: clear the dialog
}
