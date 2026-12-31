#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
// 0x004af894 CDisplay_UpdatePlayerVisibility

#include "CDisplay.h"
#include "EQMisc.h"   // camera_view

#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // _imp__t3dSetActorInvisible



// 0x004af894
void CDisplay::UpdatePlayerVisibility(EQPlayer* targetEntity)
{
    if (WorldDisplayStarted == 0)
        return;

    EQPlayer* currentEntity = targetEntity;
    if (currentEntity == 0) {
        currentEntity = g_pEntityList;
        if (currentEntity == 0)
            return;
    }

    int visibleState = 1;
    do {
        if (currentEntity->BodyType < 0x41) {   // a body type without a client text (GetBodyTypeDesc names none): stays a number
            int visibility = IsInvisible(g_pSelf, currentEntity); // 0x004afa90
            if (visibility == 0) {
                if (currentEntity == g_pSelf || currentEntity == g_pControlledPlayer) {
                    if (camera_view == 0) {   // 0x0063be68
                        g_pDisplay->UpdateNameSprite(currentEntity); // 0x004b0b8c
                        goto next;
                    }
                } else {
                    if (((char)(currentEntity)->Type == 1 && currentEntity->MovementSpeed == 0.0f)
                        || (char)(currentEntity)->ActorInfo->MovementRepeatCount != 0) {
                        currentEntity->ActorInfo->LastRenderTime = GameTimeMs;
                    }

                    unsigned char type = currentEntity->Type;
                    if (type < 2 && currentEntity->HpCurrent >= 1
                        && (type != 1 || currentEntity->MovementSpeed != 0.0f)
                        && currentEntity->Race != RACE_SHIP
                        && currentEntity->Race != RACE_LAUNCH
                        && currentEntity->Race != RACE_BOAT) {
                        EQPMInfo* entityActor = currentEntity->ActorInfo;
                        if ((char)(entityActor)->MovementRepeatCount == 0) {
                            if ((int)(entityActor)->Mount != 0)
                                entityActor = entityActor->Mount->ActorInfo;
                            if ((unsigned int)(GameTimeMs - (int)(entityActor)->LastRenderTime) > 0x2ee0)
                                visibility = visibleState;
                        }
                    } else if (currentEntity->ActorInfo->IsCorpseHidden == 1) {
                        visibility = visibleState;
                    }
                }
            }

            EQPlayer* mount = currentEntity->ActorInfo->Mount;
            if (mount != 0) {
                int actorInstance = (int)(mount)->ActorInfo->ActorInstance;
                if (actorInstance != 0) {
                    _imp__t3dSetActorInvisible(actorInstance, visibility);   // 0x007f9ac0
                    visibility = visibleState;
                } else {
                    visibility = visibleState;
                }
            }

            if ((int)(currentEntity)->ActorInfo->ActorInstance != 0) {
                if (visibility == 0) {
                    if (currentEntity->IsUntexturedHorse() != 0) // 0x0051fc6d
                        visibility = visibleState;
                    if ((short)(currentEntity)->Race == RACE_HORSE) {
                        EQPlayer* mountOrRider = currentEntity->ActorInfo->Rider;
                        if (mountOrRider != 0 && mountOrRider->HasInvalidRiderTexture() != 0) // 0x0051fca6
                            visibility = visibleState;
                    }
                }
                _imp__t3dSetActorInvisible((int)(currentEntity)->ActorInfo->ActorInstance, visibility);   // 0x007f9ac0
            }

            g_pDisplay->UpdateNameSprite(currentEntity); // 0x004b0b8c
            if (targetEntity != 0)
                return;
        }
next:
        currentEntity = currentEntity->Next;
    } while (currentEntity != 0);
}
