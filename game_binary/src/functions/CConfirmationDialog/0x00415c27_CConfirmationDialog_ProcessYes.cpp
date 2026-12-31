#include "CSpellBookWnd.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "COptionsWnd.h"
#include "CVideoModesWnd.h"
#include "EQ_PC.h"
#include "EQPlayer.h"
#include <string.h>  // strcpy (the real C runtime header)
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
#include "CCharacterSelect.h"
// 0x00415c27 CConfirmationDialog_ProcessYes
// Twin: ProcessNo 0x00416070 (same frame/layout, no param here, more cases)

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a
extern "C" void __cdecl token_string_to_client_PARAM(int, int, int, int, int, int, int, int, int, int, int, int, int);   // 0x004ef33d



#include "CEverQuest.h"


#include "StringTable.h"







#include "CConfirmationDialog.h"
#include "EQMisc.h"   // g_WaitingForServerAck
void CConfirmationDialog::ProcessYes()   // 0x00415c27
{
    sacrificeMsg sacrifice;   // message 0x41EA
    char buf[0x8c];   // one buffer for the messages built below (guildReply 0x4118 at +0x4, guildPeace 0x4193 / 0x4194 at +0x0, newSurname 0x41C4 at +0x28, doPlayer 0x406C at +0x8, translocateMsg 0x4206 at +0x30): the original's frame has them in this one 0x8C-byte slot

    switch (Category) {
    case 0: {
        guildReply& gi = *(guildReply*)&buf[0x4];   // message 0x4118, in the shared buffer
        strcpy(gi.source, g_pCharInfo->Name);  // 0x005c63c0
        strcpy(gi.target, RequesterName);  // 0x005c63c0
        gi.guild = GuildId;
        gi.status = GuildRank;
        send_message((int)&g_world, OP_GuildInviteAccept, &gi, sizeof(gi), 1);   // 0x0054e51a
        break;
    }
    case 1: {
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_PVP_ON, 0)), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        send_message((int)&g_world, OP_BecomePK, 0, 0, 1);   // 0x0054e51a
        break;
    }
    case 2:
        ResurrectPacket.consent = 1;
        send_message((int)&g_world, OP_RezzAnswer, (char*)&ResurrectPacket, sizeof(ResurrectPacket), 1);   // 0x0054e51a
        break;
    case 5:
        g_pCharInfo->DestroyHeldItemOrMoney(); // 0x004d0d88
        break;
    case 8: {
        guildPeace& gp = *(guildPeace*)&buf[0x0];   // message 0x4193, in the shared buffer
        strcpy(gp.target, RequesterName);  // 0x005c63c0
        strcpy(gp.source, g_pCharInfo->Name);  // 0x005c63c0
        gp.warWith = (int)GuildId;
        gp.days = GuildWarData;
        gp.status = 0;
        send_message((int)&g_world, OP_GuildWarAnswer, &gp, sizeof(gp), 1);   // 0x0054e51a
        break;
    }
    case 9: {
        guildPeace& gp = *(guildPeace*)&buf[0x0];   // message 0x4194, in the shared buffer
        strcpy(gp.target, RequesterName);  // 0x005c63c0
        strcpy(gp.source, g_pCharInfo->Name);  // 0x005c63c0
        gp.warWith = (int)GuildId;
        gp.days = GuildWarData;
        gp.status = 0;
        send_message((int)&g_world, OP_GuildPeaceAnswer, &gp, sizeof(gp), 1);   // 0x0054e51a
        break;
    }
    case 0xa: {
        newSurname& surname = *(newSurname*)&buf[0x28];   // message 0x41C4, in the shared buffer
        strcpy(surname.name, g_pCharInfo->Name);  // 0x005c63c0
        surname.status = 0;
        strcpy(surname.lastName, Surname);  // 0x005c63c0
        send_message((int)&g_world, OP_Surname, &surname, sizeof(surname), 1);   // 0x0054e51a
        {
            g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_SUBMITTING_SURNAME_TO_SERVER_FOR_APPROVAL, 0)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        }
        break;
    }
    case 0xd: {
        doPlayer& gmkill = *(doPlayer*)&buf[0x8];   // message 0x406C, in the shared buffer
        strcpy(gmkill.target, TargetName);  // 0x005c63c0
        strcpy(gmkill.source, KillerName);  // 0x005c63c0
        send_message((int)&g_world, OP_GMKill, &gmkill, sizeof(gmkill), 1);   // 0x0054e51a
        token_string_to_client_PARAM(0, STR_KILLING_CONFIRMED, 0xd, (int)TargetName, 0, 0, 0, 0, 0, 0, 0, 0, 0);   // 0x004ef33d
        break;
    }
    case 0x14: {
        sacrifice.necroID = 0;
        sacrifice.playerID = (int)g_pSelf->SpawnId;
        sacrifice.response = 1;
        send_message((int)&g_world, OP_Sacrifice, (char*)&sacrifice, sizeof(sacrifice), 1);   // 0x0054e51a
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_AGREED_TO_BE_SACRIFICED, 0)), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        break;
    }
    case 0x15:
        g_pEverQuest->DropHeldItemOnGround(0); // 0x00530d7e
        break;
    case 0x16:
        ++g_WaitingForServerAck;
        send_message((int)&g_world, OP_LootItem, (char*)&LootPacket, sizeof(LootPacket), 1);   // 0x0054e51a
        break;
    case 0x17: {
        send_message((int)&g_world, OP_GuildDelete, &g_pCharInfo->GuildId, 2, 1);   // 0x0054e51a
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOUR_GUILD_HAS_BEEN_DISBANDED_ALL, 0)), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        break;
    }
    case 0x19: {
        translocateMsg& transloc = *(translocateMsg*)&buf[0x30];   // message 0x4206, in the shared buffer; only is_ok is set, the other fields go out as they are
        transloc.is_ok = 1;
        send_message((int)&g_world, OP_Translocate, &transloc, sizeof(transloc), 1);   // 0x0054e51a
        break;
    }
    case 0x1a:
        g_pEverQuest->DropHeldMoneyOnGround(0); // 0x005313b3
        break;
    case 0x1b:
        g_pCharacterSelect->DeleteCharacter(); // 0x0040f93e
        break;
    case 0x1c:
        g_pOptionsWnd->ResetKeysToDefault(); // 0x0042b399
        break;
    case 0x1f:
        g_pVideoModesWnd->Deactivate();
        break;
    case 0x20:
        AnswerPacket.status = 1;
        send_message((int)&g_world, OP_Approve, &AnswerPacket, sizeof(AnswerPacket), 1);   // 0x0054e51a
        ResetFocusOnClose(); // 0x0041604b
        break;
    case 0x21:
        g_pOptionsWnd->RestoreDefaultColors(); // 0x0042ca2a
        break;
    case 0x22:
        g_pSpellBookWnd->RequestSpellDeletion(SpellToDelete); // 0x004356a1
        break;
    }
}
