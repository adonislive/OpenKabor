#include "EQ_Columns.h"
#include "Packets.h"   // _EQSuccessfulHit, message 0x4058
#include "EQ_Main.h"
#include "CSpellBookWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x004e0907 msg_successful_hit

extern "C" {
    // each "extern" line below that names a data file is defined there
#pragma bss_seg(".datz$007f9528")
extern "C" { EQ_Columns* g_0x007f9528; }   // 0x007f9528 zero-fill: placed by its section name
#pragma bss_seg()
    extern unsigned char g_0x008092d8;        // is_new_ui (CEverQuest_data.cpp)
}

#include "CDisplay.h"
#include "EQ_Character.h"
#include "CEverQuest.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_bNewUI



extern "C" void __cdecl msg_successful_hit(_EQSuccessfulHit* msg)   // 0x004e0907; message 0x4058
{
    unsigned short selfSpawnId = g_pSelf->SpawnId;
    char isHitInRange = 1;
    unsigned short sourceSpawnId = msg->source;
    int zero = 0;

    if (sourceSpawnId == selfSpawnId ||
        msg->target == selfSpawnId) {
        if (msg->target == selfSpawnId &&
            sourceSpawnId != selfSpawnId) {
          char hitType = (char)msg->type;
          if (hitType == (char)0xe7) goto dodamage;
          if (msg->damage > 0) goto dodamage;
          if ((unsigned char)hitType != 0xe7) goto done;
dodamage:
          {
            int damageValue = msg->damage;
            if (damageValue > 0) {
                if (g_bNewUI != 0) {
                    if (g_pSpellBookWnd->Activated != 0) {   // 0x0063d64c
                        g_pSpellBookWnd->Deactivate();   // 0x0063d64c
                    }
                } else {
                    EQ_Main* classicUI = g_pEQMain;
                    if (classicUI != 0) {
                        if (classicUI->CurrentScreen == 5 &&
                            (char)g_pSelf->StandingState == 0x6e) {
                            g_pSelf->ChangeStance(0x64); // 0x0050be3c
                        }
                        EQPMInfo* actor = g_pSelf->ActorInfo;
                        if (actor != 0 && (int)(actor)->Mount != 0) {
                            g_pEverQuest->DeacSpellScreen(); // 0x00545caf
                        }
                    }
                }
                if (g_pColumns != 0 && g_pColumns->Active != 0) {
                    g_pColumns->Deactivate();
                }
                if ((char)msg->type == (char)0xe7)
                    goto done;
                damageValue = msg->damage;
                g_pCharInfo->ModifyCurHP(-damageValue, zero); // 0x004b8dce
                g_pSelf->HpCurrent = g_pCharInfo->Cur_HP(zero); // 0x004b912f
            } else {
                if (damageValue >= 0)
                    goto done;
                g_pCharInfo->ModifyCurHP(-damageValue, zero); // 0x004b8dce
                g_pSelf->HpCurrent = g_pCharInfo->Cur_HP(zero); // 0x004b912f
            }
          }
        }
    } else {
        unsigned short targetSpawnId = msg->target;
        EQPlayer* targetEntity;
        if (targetSpawnId <= 0 || targetSpawnId >= 5000)
            targetEntity = 0;
        else
            targetEntity = g_EntityArray[targetSpawnId];
        if (g_pDisplay->PlayerSimpleDistance(g_pSelf, targetEntity, 1.0f) > 75.0f) // 0x004b1f2e
            isHitInRange = 0;
    }
done:
    g_pEverQuest->ReportSuccessfulHit(msg, *(int*)&isHitInRange, zero); // 0x005297d2
}
