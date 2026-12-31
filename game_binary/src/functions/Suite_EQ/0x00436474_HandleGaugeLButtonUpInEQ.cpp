#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_GroupNames, g_GroupIsValidList

// 0x00436474 HandleGaugeLButtonUpInEQ
// Mac (__Z24HandleGaugeLButtonUpInEQi) and PPC (HandleGaugeLButtonUpInEQ__Fi); ours: setTargetBasedOnIndex. A left
// click on a gauge targets what it shows: type 1 yourself, 11-15 a group member, 16 your pet, 17-21 a group member's
// pet. Caller: CGaugeWnd::HandleLButtonUp 0x005c2cd0. One of the Suite_EQ module's free functions.
void __cdecl HandleGaugeLButtonUpInEQ(int targetIndex)   // 0x00436474
{
    EQPlayer* entity;
    EQPlayer* entityPtr;

    if (targetIndex != 1) {
        if (targetIndex <= 10) return;
        if (targetIndex > 15) {
            if (targetIndex != 0x10) {
                if (targetIndex <= 0x10) return;
                if (targetIndex > 0x15) return;
                {
                    int i = targetIndex - 0x11;
                    if (g_GroupNames[i][0] == 0) return;   // 0x007912b5
                    entityPtr = g_GroupMembers[i];
                }
                if (entityPtr == 0) return;
                {
                    EQPMInfo* actor = (entityPtr)->ActorInfo;
                    if (actor == 0) return;
                    unsigned short entityId = (unsigned short)(actor)->PetID;
                    if (entityId == 0xffff) return;
                    if (entityId > 0 && entityId < 0x1388) {
                        entity = g_EntityArray[entityId];
                    } else {
                        entity = 0;
                    }
                }
                if (entity != 0) {
                    g_pTarget = entity;
                }
                return;
            }
            entityPtr = g_pCharInfo->SpawnInfo;
            if (entityPtr == 0) return;
            {
                EQPMInfo* actor = (entityPtr)->ActorInfo;
                if (actor == 0) return;
                unsigned short entityId = (unsigned short)(actor)->PetID;
                if (entityId == 0xffff) return;
                if (entityId > 0 && entityId < 0x1388) {
                    entity = g_EntityArray[entityId];
                } else {
                    entity = 0;
                }
            }
            if (entity != 0) {
                g_pTarget = entity;
            }
            return;
        } else {
            int i = targetIndex - 0xb;
            if ((int)g_GroupNames[i] == 0) return;   // 0x007912b5
            EQPlayer* target = g_GroupMembers[i];
            if (target != 0) {
                g_pTarget = target;
                EQPlayer* self = g_pSelf;
                if (self == 0) return;
                EQPMInfo* actorInfo = (self)->ActorInfo;
                if (actorInfo == 0) return;
                actorInfo->GroupIndex = i;
                return;
            }
            g_pTarget = 0;
            return;
        }
    }
    entity = g_pSelf;
    if (entity != 0) {
        g_pTarget = entity;
    }
}
