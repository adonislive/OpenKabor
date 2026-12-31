#include "EQ_HSlider2.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "Packets.h"   // TradeRequest_Struct, message 0x40E6 in; ChannelMessage_Struct 0x4107, CancelTrade_Struct 0x40DB, moveMoney 0x412D, eq_exception 0x4148 out
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // strcpy (the real C runtime header)
extern "C" int g_0x00798738; // CampingInProgress (the C name 0x00530829 defines -- SH)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
#include "CTradeWnd.h"
// 0x004e590c msg_begin_trade

extern "C" unsigned char g_0x008092d8;    // is_new_ui
#include "EQ_Main.h"
extern "C" int g_0x007d0258;    // g_characterStatusEffect
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQMisc.h"
extern "C" void __cdecl send_message(void*, int, void*, int, int);  // 0x0054e51a; send_message

#include "CEverQuest.h"
#include "EQPMInfo.h"
extern "C" char CEverQuest_IsOkToTransact();   // the definer's declaration (_CEverQuest_IsOkToTransact, 0x0054825c CEverQuest_IsOkToTransact, a C name)

void __cdecl msg_begin_trade(TradeRequest_Struct* msg)   // 0x004e590c; message 0x40E6
{
    int zero = 0;
    char trade_notification_text[512];
    eq_exception errorData;
    moveMoney coin_message;
    int target_entity[1];
    short message_length;
    union { char (__cdecl* f)(); char (CEverQuest::*m)(); } u;   // 0x0054825c: the definer's C function, called with the CEverQuest pointer in ECX as before (the reverse union)
    u.f = &CEverQuest_IsOkToTransact;   // 0x0054825c

    EQPlayer* player;
    unsigned short id = msg->from_id;
    if (id > 0 && id < 0x1388) {
        player = g_EntityArray[id];
        target_entity[0] = (int)player;
    } else {
        target_entity[0] = zero;
        player = (EQPlayer*)zero;
    }
    if (player == (EQPlayer*)zero)
        return;

    if (g_bNewUI != zero) {
        // new UI
        if ((g_pEverQuest->*u.m)() == 0) {
            // build A
            struct { ChannelMessage_Struct msg; char room[0x7FE]; } tmA;   // the message with room for its text: the 0x888 bytes the original holds
            strcpy(tmA.msg.sender, g_pSelf->Name);  // 0x005c63c0
            target_entity[0] = (int)(player)->Name;
            strcpy(tmA.msg.targetname, player->Name);  // 0x005c63c0
            build_token_string_PARAM((char*)(tmA.msg.message), (int)(STR_TRADE_BUSY), g_pSelf->Name, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero);
            tmA.msg.chan_num = 7;
            tmA.msg.language = g_pEverQuest->GetCurrentLanguage(); // 0x005389d3
            tmA.msg.skill_in_language = 0x64;
            message_length = (short)(strlen(tmA.msg.message) + 0x8d);  // 0x005c69d0
            send_message(&g_world, OP_ChannelMessage, tmA.msg.targetname, message_length, 1);   // 0x0054e51a
            ((CancelTrade_Struct*)&msg)->fromid = (player)->SpawnId;   // label: the 0x40DB cancel goes out in this parameter's own 4-byte slot, as the original does (the request is read by then): +0 the partner's id, +2 ours
            ((CancelTrade_Struct*)&msg)->action = g_pSelf->SpawnId;
            send_message(&g_world, OP_CancelTrade, &msg, 4, 1);   // 0x0054e51a
            build_token_string_PARAM((char*)(trade_notification_text), (int)(STR_TRADE_INTERESTED), (char*)target_entity[0], (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero);
            g_pEverQuest->dsp_chat(trade_notification_text, 0x111, 1); // 0x00537f99
            return;
        }
        g_pTradeWnd->Activate(player, 1); // 0x004392c9
        return;
    }
    {
        // classic UI
        EQPlayer* self = g_pSelf;
        EQ_Main* main = g_pEQMain;
        if (main != (EQ_Main*)zero
            && main->CurrentScreen < 5
            && main->WorldContainer == (EQ_Container*)zero
            && (int)(self)->ActorInfo->DeathTimer == zero
            && g_CampingInProgress == zero   // 0x00798738
            && g_WaitingForNPC == zero
            && g_WaitingForServerAck == zero) {
            // do trade
            EQ_HSlider2* hs2 = g_pHSlider2;
            if (hs2 != (EQ_HSlider2*)zero && hs2->Active != zero)
                hs2->Deactivate();
            EQ_HSlider* hs = g_pHSlider;
            if (hs != (EQ_HSlider*)zero && hs->Active != zero) {
                hs->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
            EQ_Item* item = g_pCharInfo->Inventory[0];
            if ((int)item != zero) {
                if ((char)(player)->Type == 1 || CanDrop(item, zero) != zero) {
                    g_pEQMain->MoveItem(zero, 0xbb8, 1, 1); // 0x0047db86
                    g_pDisplay->CursorHasItem = (char)zero;
                }
            }
            if (g_ScreenMode == 2) {
                g_ScreenMode = 1;
                if (g_pEQMain != (EQ_Main*)zero)
                    g_pEQMain->NeedsRedraw = 1;
                g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
            }
            g_pEQMain->Deactivate();   // vtable slot 2
            g_pTradeTarget = player;
            g_pEQMain->PreviousScreen = g_pEQMain->CurrentScreen;
            g_pEQMain->CurrentScreen = 4;
            g_pEQMain->TradeOpen = 1;
            g_pEQMain->TradeInputEnabled = 1;
            g_pEQMain->Activate();   // vtable slot 1
            g_pTarget = player;
            g_pEQMain->TradeAcceptedSelf = zero;
            g_pEQMain->TradeAcceptedOther = zero;
            int sec = g_WaitingForNPC + 1;
            g_WaitingForNPC = sec;
            if (sec != 1) {
                errorData.oldNum = -4;
                errorData.newNum = sec;
                errorData.msg = 0x11;
                send_message(&g_world, OP_ClientError, &errorData, 0x5c, 1);   // 0x0054e51a
            }
            g_WaitingForNPC = 1;
            if (g_pDisplay->CursorMoneyType == zero)
                return;
            coin_message.to = 3;
            coin_message.from = zero;
            if (g_pCharInfo->CursorPlatinum > zero) {
                coin_message.typeFrom = 3;
                coin_message.typeTo = 3;
                coin_message.amt = g_pCharInfo->CursorPlatinum;
                send_message(&g_world, OP_MoveCoin, &coin_message, 0x14, 1);   // 0x0054e51a
                g_pEQMain->TradeMyMoney[0] += g_pCharInfo->CursorPlatinum;
                g_pCharInfo->CursorPlatinum = zero;
            }
            if (g_pCharInfo->CursorGold > zero) {
                coin_message.typeFrom = 2;
                coin_message.typeTo = 2;
                coin_message.amt = g_pCharInfo->CursorGold;
                send_message(&g_world, OP_MoveCoin, &coin_message, 0x14, 1);   // 0x0054e51a
                g_pEQMain->TradeMyMoney[1] += g_pCharInfo->CursorGold;
                g_pCharInfo->CursorGold = zero;
            }
            if (g_pCharInfo->CursorSilver > zero) {
                coin_message.typeFrom = 1;
                coin_message.typeTo = 1;
                coin_message.amt = g_pCharInfo->CursorSilver;
                send_message(&g_world, OP_MoveCoin, &coin_message, 0x14, 1);   // 0x0054e51a
                g_pEQMain->TradeMyMoney[2] += g_pCharInfo->CursorSilver;
                g_pCharInfo->CursorSilver = zero;
            }
            if (g_pCharInfo->CursorCopper > zero) {
                coin_message.typeFrom = zero;
                coin_message.typeTo = zero;
                coin_message.amt = g_pCharInfo->CursorCopper;
                send_message(&g_world, OP_MoveCoin, &coin_message, 0x14, 1);   // 0x0054e51a
                g_pEQMain->TradeMyMoney[3] += g_pCharInfo->CursorCopper;
                g_pCharInfo->CursorCopper = zero;
            }
            g_pDisplay->CursorMoneyType = (char)zero;
            return;
        }
        // classic reject -> build B
        struct { ChannelMessage_Struct msg; char room[0x7FE]; } tmB;   // the message with room for its text: the 0x888 bytes the original holds
        strcpy(tmB.msg.sender, self->Name);  // 0x005c63c0
        target_entity[0] = (int)(player)->Name;
        strcpy(tmB.msg.targetname, player->Name);  // 0x005c63c0
        build_token_string_PARAM((char*)(tmB.msg.message), (int)(STR_TRADE_BUSY), g_pSelf->Name, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero);
        tmB.msg.chan_num = 7;
        tmB.msg.language = g_pEverQuest->GetCurrentLanguage(); // 0x005389d3
        tmB.msg.skill_in_language = 0x64;
        message_length = (short)(strlen(tmB.msg.message) + 0x8d);  // 0x005c69d0

        // build B's own send
        send_message(&g_world, OP_ChannelMessage, tmB.msg.targetname, message_length, 1);   // 0x0054e51a
        ((CancelTrade_Struct*)&msg)->fromid = (player)->SpawnId;   // label: the 0x40DB cancel goes out in this parameter's own 4-byte slot, as the original does (the request is read by then): +0 the partner's id, +2 ours
        ((CancelTrade_Struct*)&msg)->action = g_pSelf->SpawnId;
        send_message(&g_world, OP_CancelTrade, &msg, 4, 1);   // 0x0054e51a
        build_token_string_PARAM((char*)(trade_notification_text), (int)(STR_TRADE_INTERESTED), (char*)target_entity[0], (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero);
        g_pEverQuest->dsp_chat(trade_notification_text, 0x111, 1); // 0x00537f99
    }
}
