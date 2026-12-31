#include "EQ_Main.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CLootWnd.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8; _EverQuestinfo, g_EverQuestinfo
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x0063beb0; // oldScreenMode
// 0x00528e16 CEverQuest::ReportDeath (__thiscall, this=EDI, zero=EBX)

extern "C" {
    // each "extern" line in this block that names a data file is defined there; g_0x007f9574 (CEverQuest_data.cpp) too
#pragma bss_seg(".datz$00798678")
extern "C" { char g_0x00798678; }   // 0x00798678 zero-fill: placed by its section name
#pragma bss_seg()
    extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (CEverQuest_data.cpp)
    extern unsigned char g_0x008092d8;        // is_new_ui (CEverQuest_data.cpp)
#pragma bss_seg(".datz$0063d65c")
class CLootWnd; extern "C" { CLootWnd* g_0x0063d65c; }   // 0x0063d65c zero-fill: placed by its section name
#pragma bss_seg()
    extern char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h, char[64])

    int  __cdecl send_message(int, int, char*, int, int);  // 0x0054e51a; send_message
    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
}






#include "StringTable.h"
#include "CTradeWnd.h"
#include "CMerchantWnd.h"
#include "CTrackingWnd.h"


#include "CEverQuest.h"
#include "Packets.h"   // Death_Struct, message 0x404A

#include "CDisplay.h"
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
// 0x00528e16
void CEverQuest::ReportDeath(Death_Struct* death)   // 0x00528e16; message 0x404A
{
    int zero = 0;
    _EQSuccessfulHit hit;   // the 0x4058 record ReportSuccessfulHit prints
    SpawnPair spawnPair;
    int isPlayerDead;
    int shouldDisplayDeathMessage;
    char deathMessage[512];
    char tokenBuffer[256];
    EQPlayer* deadEntity;
    EQPlayer* killerEntity;
    char* deadEntityName;
    int stringId;
    int type;
    unsigned short killerId2;

    *(char*)&shouldDisplayDeathMessage = 1;
    unsigned short deadId = death->spawn_id;
    *(char*)&isPlayerDead = (char)zero;
    if (deadId <= 0 || deadId >= 5000)
        deadEntity = 0;
    else
        deadEntity = g_EntityArray[deadId];

    if (deadEntity != 0) {

    EQPlayer* self = g_pSelf;
    if (deadEntity == self && deadEntity->StandingState == 0x66)
        *(char*)&isPlayerDead = 1;

    if (deadEntity->SpawnId == (unsigned short)g_DuelTarget) {
        if (death->killer_id == self->SpawnId && g_InDuel != 0) {
            build_token_string_PARAM((char*)(tokenBuffer), (int)(STR_HAS_DEFEATED_IN_A_DUEL_TO), g_pSelf->Name, (char*)((int)(deadEntity->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            dsp_chat(tokenBuffer, 0x10d, 1);
            spawnPair.dead = deadEntity->SpawnId;
            spawnPair.killer = g_pSelf->SpawnId;
            send_message((int)&g_world, OP_ReportDeath, (char*)&spawnPair, sizeof(spawnPair), 1);   // 0x0054e51a
        } else {
            build_token_string_PARAM((char*)(tokenBuffer), (int)(STR_YOUR_CHALLENGE_TO_DUEL_HAS_BEEN_CANCELLED_BY), (char*)(deadEntity->Name), (char*)((int)(deadEntity->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            dsp_chat(tokenBuffer, 0x10d, 1);
        }
        g_InDuel = (char)zero;
        g_DuelTarget = (short)zero;
        g_DuelChallenger = (short)zero;
    }

    if (g_bNewUI != 0) {
        if (g_pTradeTarget != 0 && g_pTradeTarget == deadEntity)
            g_pTradeWnd->Deactivate();
    } else {
        EQ_Main* em = g_pEQMain;
        if (em != 0 && em->TradeOpen != 0 && g_pTradeTarget != 0 && g_pTradeTarget == deadEntity)
            em->cancelTrade(); // 0x00470ee3
    }

    if (deadEntity == g_pMerchant) {
        if (g_bNewUI != 0) {
            g_pMerchantWnd->Deactivate();
        } else {
            EQ_Main* em = g_pEQMain;
            if (em != 0 && em->MerchantOpen != 0) {
                em->ClearItems(); // 0x0047f0bb
                g_pEQMain->ReleaseMerchant(); // 0x0047f11d
            }
        }
    }

    if (deadEntity == g_pBanker)
        LeaveBankMode(zero);

    if (deadEntity == g_pCorpse && g_bNewUI == 0) {
        EQ_Main* em = g_pEQMain;
        if (em != 0 && em->LootOpen != 0) {
            em->ClearLoot(); // 0x0047f279
            g_pEQMain->ReleaseLoot(); // 0x0047f2bd
        }
    }

    if (deadEntity == g_pSelf && g_bNewUI != 0)
        g_pLootWnd->Deactivate(1); // 0x00426559; g_pLootWnd 0x0063d65c

    if (deadEntity == g_pGMSpawn)
        LeaveGuildMaster();

    if (g_SkillInUse != -1 && g_pTrackingHiddenTarget == deadEntity) {   // 0x007989e2
        g_SkillInUse |= 0xffff;   // 0x007989e2
        g_pTrackingHiddenTarget = (EQPlayer*)zero;
        char* msg = g_pStringTable->getString(STR_YOU_HAVE_LOST_YOUR_TARGET, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
    }

    if (deadEntity == g_pTarget) {
        g_pTarget = (EQPlayer*)zero;
        g_EverQuestinfo.SetAutoAttack(zero);
        EQ_Main* em = g_pEQMain;
        if (em != 0) {
            em->NeedsRedraw = 1;
            goto LAB_5290ae;
        }
    } else {
LAB_5290ae:
        {
            EQ_Main* em = g_pEQMain;
            if (em != 0 && deadEntity == em->InspectTarget) {
                if (g_0x0063beb0 == 2) {
                    g_ScreenMode = 2;
                    g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
                    g_pEQMain->PreviousScreen = (char)zero;
                }
                g_pEQMain->Deactivate();   // vtable slot 2
                { EQ_Main* e2 = g_pEQMain; e2->CurrentScreen = e2->PreviousScreen; }
                g_pEQMain->Activate();   // vtable slot 1
            }
        }
    }

    if (g_GroupLeader[0] != 0) {
        int* groupMemberPtr = (int*)g_GroupMembers;
        char* partyMemberPtr = g_GroupNames[0];   // 0x007912b5
        int counter = 5;
        EQPlayer* gm;
        do {
            if (*partyMemberPtr != 0 && (gm = (EQPlayer*)*groupMemberPtr) == deadEntity) {
                gm->HpCurrent = -0xb;
                if (g_pEQMain != 0)
                    g_pEQMain->NeedsRedraw = 1;
            }
            partyMemberPtr += 0x40;
            groupMemberPtr += 1;
            counter--;
        } while (counter != 0);
    }

    if (g_bNewUI != 0) {
        g_pTrackingWnd->RemovePlayerFromTracking(deadEntity); // 0x00438f7c
    } else {
        if (g_pEQMain != 0) {
            EQ_Main* em = g_pEQMain;
            short trackingIndex = 0;
            while (trackingIndex < 1000) {
                if (em->TrackList[trackingIndex].Entity == deadEntity) {
                    int idx = (int)trackingIndex;
                    em->TrackList[idx].Entity = (EQPlayer*)zero;
                    g_pEQMain->TrackList[idx].Distance = -1.0f;
                    g_pEQMain->TrackList[idx].Index = -1;
                    g_pEQMain->TrackList[idx].Flags = zero;
                    break;
                }
                trackingIndex++;
            }
        }
    }

    killerId2 = death->killer_id;
    if (killerId2 <= 0 || killerId2 >= 5000)
        killerEntity = 0;
    else
        killerEntity = g_EntityArray[killerId2];

    if (killerEntity != g_pSelf &&
        death->spawn_id != g_pSelf->SpawnId &&
        g_pDisplay->PlayerDistance(g_pSelf, deadEntity, 0.0f) > 50.0f) // 0x004b1f80
        *(char*)&shouldDisplayDeathMessage = (char)zero;

    hit.source = death->killer_id;
    hit.target = death->spawn_id;
    hit.type = death->attack_skill;
    hit.spellid = death->spell_id;
    hit.damage = death->damage;
    ReportSuccessfulHit(&hit, shouldDisplayDeathMessage, zero);

    if (deadEntity == g_pSelf) {
        LocalDeath(death, isPlayerDead);   // 0x0052afd1
        switch (death->attack_skill) {
        case 0xfa:
            strcpy(deathMessage, g_pStringTable->getString(STR_YOU_HAVE_BURNED_TO_DEATH, (bool*)(zero)));  // 0x007f9490; 0x005c63c0; 0x00550efe
            break;
        case 0xfc:
            strcpy(deathMessage, g_pStringTable->getString(STR_YOU_HAVE_FALLEN_TO_YOUR_DEATH, (bool*)(zero)));  // 0x007f9490; 0x005c63c0; 0x00550efe
            break;
        case 0xfb:
            strcpy(deathMessage, g_pStringTable->getString(STR_YOU_HAVE_CHOKED_TO_DEATH_UNABLE, (bool*)(zero)));  // 0x007f9490; 0x005c63c0; 0x00550efe
            break;
        default:
            if ((short)death->killer_id == 0) {
                strcpy(deathMessage, g_pStringTable->getString(STR_YOU_DIED, (bool*)(zero)));  // 0x007f9490; 0x005c63c0; 0x00550efe
            } else if (killerEntity != 0) {
                build_token_string_PARAM((char*)(deathMessage), (int)(STR_YOU_HAVE_BEEN_SLAIN_BY), (char*)(stripName(killerEntity->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            } else {
                build_token_string_PARAM((char*)(deathMessage), (int)(STR_YOU_HAVE_BEEN_SLAIN_BY_AN), 0, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            }
        }
    } else {
        switch (death->attack_skill) {
        case 0xfa:
            build_token_string_PARAM((char*)(deathMessage), (int)(STR_HAS_BURNED_TO_DEATH), (char*)(stripName(deadEntity->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            break;
        case 0xfb:
            build_token_string_PARAM((char*)(deathMessage), (int)(STR_HAS_CHOKED_TO_DEATH_UNABLE_TO), (char*)(stripName(deadEntity->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            break;
        case 0xfc:
            build_token_string_PARAM((char*)(deathMessage), (int)(STR_HAS_FALLEN_TO_THEIR_DEATH), (char*)(stripName(deadEntity->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            break;
        default:
            if ((short)death->killer_id == 0) {
                build_token_string_PARAM((char*)(deathMessage), (int)(STR_DIED), (char*)(stripName(deadEntity->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            } else if ((short)death->killer_id == (short)((EQPlayer*)(g_pCharInfo)->SpawnInfo)->SpawnId) {
                build_token_string_PARAM((char*)(deathMessage), (int)(STR_YOU_HAVE_SLAIN), (char*)(stripName(deadEntity->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            } else if (killerEntity != 0) {
                if (killerEntity == deadEntity && deadEntity->Type == 1) {
                    *(char*)&shouldDisplayDeathMessage = (char)zero;
                    goto LAB_52943d;
                }
                build_token_string_PARAM((char*)(deathMessage), (int)(STR_HAS_BEEN_SLAIN_BY), (char*)(stripName(deadEntity->Name)), (char*)((int)stripName(killerEntity->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            } else {
                build_token_string_PARAM((char*)(deathMessage), (int)(STR_HAS_BEEN_SLAIN_BY_AN_UNSEEN), (char*)(stripName(deadEntity->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            }
        }
    }

LAB_52943d:
    deadEntity->IDied(death); // 0x0050b637
    if (deadEntity == g_pSelf) {
        dsp_chat(deathMessage, 0x115, 1);
    } else if (*(char*)&shouldDisplayDeathMessage != 0) {
        dsp_chat(deathMessage, 0x116, 1);
    }

    } else {
        EQTRACE("Couldn't find player that died (id %u)! (player_died == NULL in ReportDeath())\n", deadId);   // 0x00402314; 0x00612320
    }
}
