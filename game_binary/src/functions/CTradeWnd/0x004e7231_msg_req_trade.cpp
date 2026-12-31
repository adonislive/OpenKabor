extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "EQ_Main.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "Packets.h"   // TradeRequest_Struct, message 0x40D1 in, 0x40E6 out; refuseTrade, 0x40D6 out; eq_exception, 0x4148 out
#include "EQPlayer.h"
extern "C" int g_0x00798738; // CampingInProgress (the C name 0x00530829 defines -- SH)
extern int g_0x00798ad8; // g_textureQuality
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
#include "CTradeWnd.h"
// 0x004e7231 msg_req_trade
// __cdecl void(TradeRequest_Struct* msg); two-path mirror on is_new_ui; shared print tail.
// The 6-byte trade-refuse packet's type byte IS shouldRefuseTrade (sent in the packet).
// bufA/bufB are DISTINCT scope-local arrays -- stack-packed onto ONE slot [ebp-0x264];
// distinct symbols stop the cross-jumper at the `lea`.

extern "C" {
    // the 14 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern unsigned char g_0x008092d8;        // is_new_ui (CEverQuest_data.cpp)
    extern char g_0x0079140c[64];    // g_GroupLeader (EQMisc.h; CEverQuest_data.cpp)
    extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (CEverQuest_data.cpp)
    extern int g_0x007d0258;        // g_characterStatusEffect (CEverQuest_data.cpp)

    void __cdecl send_message(int, int, void*, int, int);  // 0x0054e51a
}

#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPMInfo.h"
extern "C" char CEverQuest_IsOkToTransact();   // the definer's declaration (_CEverQuest_IsOkToTransact, 0x0054825c CEverQuest_IsOkToTransact, a C name)


extern "C" void __cdecl msg_req_trade(TradeRequest_Struct* msg)   // 0x004e7231; message 0x40D1
{
    eq_exception errorPacket;
    refuseTrade pkt;
    union { char (__cdecl* f)(); char (CEverQuest::*m)(); } u;   // 0x0054825c: the definer's C function, called with the CEverQuest pointer in ECX as before (the reverse union)
    u.f = &CEverQuest_IsOkToTransact;   // 0x0054825c


    if (g_bNewUI != 0) {
        // ---- PATH A (new UI) -- fall-through
        unsigned short idA = msg->from_id;
        EQPlayer* targetEntityId;
        if (idA <= 0 || idA >= 5000)
            targetEntityId = 0;
        else
            targetEntityId = g_EntityArray[idA];

        if (targetEntityId == 0)
            return;
        pkt.reason = 0;

        do {
            if (g_PlayerTrade == 0) {   // 0x00798ad8
                pkt.reason = 0x62;
                goto LAB_A_refuse;
            }
            if (g_PlayerTrade == 1) {   // 0x00798ad8
                pkt.reason = 0x63;
                if (g_GroupLeader[0] == 0)
                    goto LAB_A_refuse;
                int* p = (int*)g_GroupMembers;
                do {
                    if ((int)targetEntityId == *p)
                        pkt.reason = 0;
                    p++;
                } while ((int)p < (int)(g_GroupMembers + 5));
                if (pkt.reason != 0)
                    goto LAB_A_refuse;
            }
            if ((g_pEverQuest->*u.m)() == 0 || g_EverQuestinfo.AutoAttack != 0)   // 0x007f6ffe
                pkt.reason = 1;
            if (pkt.reason == 0) {
                g_pTradeWnd->Activate(targetEntityId, 0); // 0x0063d668; 0x004392c9
                break;
            }
LAB_A_refuse:
            {
                char bufA[512];
                pkt.target = msg->from_id;
                pkt.source = g_pSelf->SpawnId;
                send_message((int)&g_world, OP_TradeRefused, &pkt, 6, 1);   // 0x0054e51a
                build_token_string_PARAM((char*)(bufA), (int)(STR_TRADE_INTERESTED), targetEntityId->Name, 0, 0, 0, 0, 0, 0, 0, 0);
                g_pEverQuest->dsp_chat(bufA, 0x111, 1); // 0x00537f99
            }
        } while (0);
    }
    else {
        // ---- PATH B (classic UI)
        unsigned short idB = msg->from_id;
        EQPlayer* targetEntity;
        if (idB <= 0 || idB >= 5000)
            targetEntity = 0;
        else
            targetEntity = g_EntityArray[idB];

        pkt.reason = 0;
        if (targetEntity == 0)
            return;

        do {
            if (g_PlayerTrade == 0) {   // 0x00798ad8
                pkt.reason = 0x62;
                goto LAB_B_refuse;
            }
            if (g_PlayerTrade == 1) {   // 0x00798ad8
                pkt.reason = 0x63;
                if (g_GroupLeader[0] == 0)
                    goto LAB_B_refuse;
                int* p = (int*)g_GroupMembers;
                do {
                    if ((int)targetEntity == *p)
                        pkt.reason = 0;
                    p++;
                } while ((int)p < (int)(g_GroupMembers + 5));
                if (pkt.reason != 0)
                    goto LAB_B_refuse;
            }
            if (g_pEQMain != 0
                && g_pEQMain->CurrentScreen < 5
                && g_pEQMain->WorldContainer == 0
                && (int)g_pSelf->ActorInfo->DeathTimer == 0
                && g_CampingInProgress == 0   // 0x00798738
                && g_WaitingForNPC == 0
                && g_WaitingForServerAck == 0
                && g_EverQuestinfo.AutoAttack == 0) {   // 0x007f6ffe
                EQ_Main* em = g_pEQMain;
                if (g_ScreenMode == 2) {
                    g_ScreenMode = 1;
                    em->NeedsRedraw = 1;
                    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                }
                g_pEQMain->Deactivate();   // vtable slot 2
                g_pEQMain->PreviousScreen = g_pEQMain->CurrentScreen;
                g_pTradeTarget = targetEntity;
                g_pEQMain->CurrentScreen = 4;
                g_pEQMain->TradeOpen = 1;
                g_pEQMain->TradeInputEnabled = 1;
                g_pEQMain->Activate();   // vtable slot 1
                g_pTarget = targetEntity;
                TradeRequest_Struct tp;
                tp.to_id = targetEntity->SpawnId;
                tp.from_id = g_pSelf->SpawnId;
                send_message((int)&g_world, OP_TradeRequestAck, &tp, 4, 1);   // 0x0054e51a
                int count = g_WaitingForNPC + 1;
                g_WaitingForNPC = count;
                if (count != 1) {
                    errorPacket.newNum = count;
                    errorPacket.oldNum = -4;
                    errorPacket.msg = 0x10;
                    send_message((int)&g_world, OP_ClientError, &errorPacket, 0x5c, 1);   // 0x0054e51a
                }
                g_WaitingForNPC = 1;
                break;
            }
            pkt.reason = 1;
LAB_B_refuse:
            {
                char bufB[512];
                pkt.target = idB;
                pkt.source = g_pSelf->SpawnId;
                send_message((int)&g_world, OP_TradeRefused, &pkt, 6, 1);   // 0x0054e51a
                build_token_string_PARAM((char*)(bufB), (int)(STR_TRADE_INTERESTED), targetEntity->Name, 0, 0, 0, 0, 0, 0, 0, 0);
                g_pEverQuest->dsp_chat(bufB, 0x111, 1); // 0x00537f99
            }
        } while (0);
    }
}
