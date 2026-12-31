#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // memset (the real C runtime header)
// 0x00532949 CEverQuest_RightClickedOnPlayer
#pragma optimize("y", off)

extern "C" int g_0x007d0258;   // characterStatusEffect
extern "C" char  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object

extern "C" void send_message(void*, int, void*, int, int);   // 0x0054e51a (cdecl)
extern "C" void do_consider(EQPlayer*, char*);// 0x004f6364; cdecl



#include "StringTable.h"
#include "CEverQuest.h"
extern "C" char CEverQuest_IsOkToTransact();   // the definer's declaration (_CEverQuest_IsOkToTransact, 0x0054825c CEverQuest_IsOkToTransact, a C name)

#include "EQ_Character.h"
#include "CBankWnd.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8; _EverQuestinfo, g_EverQuestinfo
#include "EQPMInfo.h"
#include "Packets.h"   // req_merchant 0x400B, controlRequest 0x4126, req_guildmaster 0x409C, req_bzr_merchant 0x4216 (out)
void CEverQuest::RightClickedOnPlayer(EQPlayer* entity)   // 0x00532949
{
    union { char (__cdecl* f)(); char (CEverQuest::*m)(); } u;   // 0x0054825c: the definer's C function, called with this in ECX as before (the reverse union)
    u.f = &CEverQuest_IsOkToTransact;   // 0x0054825c
    if (!(this->*u.m)()) return;
    if ((int)entity != (int)g_pSelf) {
        unsigned char type = entity->Type;
        if (type >= 2) {
            if (LootCorpse(entity, 0) != 0) return;
        }
        else {
            unsigned char eclass = entity->Class;
            if (eclass == CLASS_MERCHANT) {
                if (g_pMerchant == 0 &&
                    g_pDisplay->PlayerDistance(entity, g_pSelf, 1.0f) <= 20.0f) { // 0x004b1f80; 0x005e3840
                    g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                    g_WaitingForNPC = 1;
                    req_merchant m;   // message 0x400B: open this merchant
                    m.merchant = (short)entity->SpawnId;
                    m.me = (short)g_pSelf->SpawnId;
                    if (g_EverQuestinfo.AutoAttack) {   // 0x007f6ffe
                        g_EverQuestinfo.SetAutoAttack(0);
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                    }
                    send_message(&g_world, OP_ShopRequest, &m, sizeof(m), 1);   // 0x0054e51a
                    return;
                }
            }
            else {
                if ((short)entity->Race == RACE_BOAT && type == 1) {
                    controlRequest boatMsg;   // message 0x4126: take or give up control of this boat
                    boatMsg.spawn_id = (short)entity->SpawnId;
                    if ((int)g_pControlledPlayer == (int)entity) {
                        boatMsg.granted = 0;
                        send_message(&g_world, OP_ControlBoat, &boatMsg, sizeof(boatMsg), 1);   // 0x0054e51a
                        g_pControlledPlayer = g_pSelf;
                        entity->MovementSpeed = 0.0f;
                        entity->MovementSpeedHeading = 0.0f;
                        return;
                    }
                    EQPlayer* cur = g_pSelf->ActorInfo->AttachedEntity;
                    if (cur == 0) return;
                    if ((int)cur != (int)entity) return;
                    boatMsg.granted = 1;
                    send_message(&g_world, OP_ControlBoat, &boatMsg, sizeof(boatMsg), 1);   // 0x0054e51a
                    return;
                }
                if (eclass == CLASS_BANKER) {
                    if (g_pBanker == 0 &&
                        g_pDisplay->PlayerDistance(entity, g_pSelf, 1.0f) <= 20.0f) { // 0x004b1f80; 0x005e3840
                        g_pBankWnd->Activate(entity); // 0x00404758
                        return;
                    }
                }
                else if (eclass >= CLASS_WARRIOR_GM && eclass <= CLASS_BEASTLORD_GM) {
                    if (g_pDisplay->PlayerDistance(entity, g_pSelf, 1.0f) <= 20.0f) { // 0x004b1f80; 0x005e3840
                        unsigned char ec = entity->Class;
                        if ((g_pCharInfo->Class + 0x10) == ec) {
                            if (g_pGMSpawn == 0) {
                                g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                                g_WaitingForNPC = 1;
                                req_guildmaster tb;   // message 0x409C: open this guildmaster (skill[] cleared)
                                tb.guildmaster = (short)entity->SpawnId;
                                tb.me = (short)g_pSelf->SpawnId;
                                int i;
                                for (i = 0; i < 100; i++) tb.skill[i] = 0;
                                tb.greed = 0.0f;
                                if (g_EverQuestinfo.AutoAttack) {   // 0x007f6ffe
                                    g_EverQuestinfo.SetAutoAttack(0);
                                    g_pEverQuest->dsp_chat( // 0x00537f99
                                        g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                                }
                                send_message(&g_world, OP_GMTraining, &tb, sizeof(tb), 1);   // 0x0054e51a
                            }
                        }
                        else {
                            char msgbuf[512];
                            build_token_string_PARAM((char*)(msgbuf), (int)(STR_YOU_ARE_NOT_A_MEMBER_OF), (char*)(g_pEverQuest->GetClassDesc(ec - 0x10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x0052d5f1 */;
                            g_pEverQuest->dsp_chat(msgbuf, 0xa, 1); // 0x00537f99
                        }
                    }
                }
                else {
                    EQPMInfo* actor = entity->ActorInfo;
                    if (actor != 0 && actor->IsTrader != 0 && g_pMerchant == 0 &&
                        g_pDisplay->PlayerDistance(entity, g_pSelf, 1.0f) <= 20.0f) { // 0x004b1f80; 0x005e3840
                        req_bzr_merchant sbuf;   // message 0x4216: open this trader
                        memset(&sbuf, 0, sizeof(sbuf));  // 0x005c6810
                        g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                        g_WaitingForNPC = 1;
                        sbuf.bzr_merc_id = (short)entity->SpawnId;
                        if (g_EverQuestinfo.AutoAttack) {   // 0x007f6ffe
                            g_EverQuestinfo.SetAutoAttack(0);
                            g_pEverQuest->dsp_chat( // 0x00537f99
                                g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                        }
                        if (entity->ActorInfo->TraderBusy != 0) {
                            g_pEverQuest->dsp_chat( // 0x00537f99
                                g_pStringTable->getString(STR_TRADER_BUSY, 0), 0xa, 1); // 0x007f9490; 0x00550efe
                            return;
                        }
                        if ((short)g_pSelf->SpawnId == (short)entity->SpawnId) {
                            g_pEverQuest->dsp_chat( // 0x00537f99
                                g_pStringTable->getString(STR_YOU_CAN_NOT_BUY_ITEMS_FROM, 0), 0xa, 1); // 0x007f9490; 0x00550efe
                            return;
                        }
                        send_message(&g_world, OP_TraderShop, &sbuf, sizeof(sbuf), 1);   // 0x0054e51a
                        return;
                    }
                }
            }
        }
        if (entity != 0 && entity->Race < 0x8cd) {
            int bt = entity->BodyType;
            if (bt == 0xb || bt == 0x41 || bt == 0x43 || bt == 0x3c) return;   // a body type without a client text (GetBodyTypeDesc names none): stays a number
        }
        do_consider(entity, " ");   // 0x004f6364; 0x005fbefc
    }
    if (g_pDisplay->CursorHasItem == 0 && g_InspectOthers != 0 &&
        g_pSelf->Deity != DEITY_MNPC) {
        g_pEverQuest->doInspect(entity); // 0x0054390e
    }
}
