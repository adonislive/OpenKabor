#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // t3dGetActorLocation, t3dSetActorLocation


// 0x004af76e
char CDisplay::UpdatePlayerActor(EQPlayer* entity)
{
    char success = 1;
    float loc[7];
    if (entity) {
        EQPMInfo* actor = entity->ActorInfo;
        if (actor) {
            int actorInstance = (int)(actor)->ActorInstance;
            if (actorInstance) {
                if (!WorldDisplayStarted) {
                } else {
                    if ((short)entity->Race == RACE_LAVA_DRAGON) {
                        t3dGetActorLocation(actorInstance, loc);   // 0x007f99c8
                        if (entity->Heading != loc[3]) {
                            (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x13, 1, 0, 1.5f, 0);   // 0x004d933a (definer takes float blendTime; overload selected first); 0x005e4f50
                        }
                    }
                    loc[0] = entity->Y;
                    loc[1] = entity->X;
                    loc[2] = entity->Z;
                    loc[3] = entity->Heading;
                    loc[4] = entity->ViewActorPitch;
                    loc[5] = 0.0f;
                    if (t3dSetActorLocation(World, (int)entity->ActorInfo->ActorInstance, loc)) {   // 0x007f9ac4
                        success = 0;
                    } else {
                        EQPlayer* mountEntity = entity->ActorInfo->Mount;
                        if (mountEntity) {
                            EQPMInfo* mountActor = (mountEntity)->ActorInfo;
                            if (mountActor) {
                                if ((int)(mountActor)->ActorInstance) {
                                    mountEntity->Y = entity->Y;
                                    mountEntity->X = entity->X;
                                    mountEntity->Z = entity->Z;
                                    mountEntity->Heading = entity->Heading;
                                    mountActor->FloorZ = entity->ActorInfo->FloorZ;
                                    int mountActInst = (int)(mountEntity)->ActorInfo->ActorInstance;
                                    t3dSetActorLocation(World, mountActInst, loc);   // 0x007f9ac4
                                }
                            }
                        }
                    }
                }
                return success;
            }
        }
    }
    return 0;
}
