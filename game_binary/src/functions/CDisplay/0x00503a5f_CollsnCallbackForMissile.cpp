#include "EQMissile.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
extern int g_0x0063be88; // pTargetSwitch_ptr_

// 0x00503a5f CollsnCallbackForMissile

extern "C" int __cdecl CollsnCallbackForMissile(unsigned long* actorArg, unsigned long* missileArg, float)   // 0x00503a5f; a C name
{
    int collidedActor = (int)actorArg;
    EQMissile* missile = (EQMissile*)missileArg;
    int shouldContinueCollision = 0;   // EBX zero cache
    int casterTargetActor = 0;          // EDX zero cache

    if (missile == 0) {
        return 1;
    }

    if (collidedActor == g_0x0063be88) goto done;
    if (collidedActor == (int)missile->ActorInfo->ActorInstance) goto done;

    if (*(int*)collidedActor != 0x18) {
        shouldContinueCollision = 1;
    } else {
        unsigned short casterId = missile->ShooterId;
        EQPlayer* caster;
        if (casterId <= 0 || casterId >= 0x1388) {
            caster = 0;
        } else {
            caster = g_EntityArray[casterId];
        }

        int casterActor;
        if (caster != 0) {
            EQPMInfo* actorData = (caster)->ActorInfo;
            casterActor = (int)(actorData)->ActorInstance;  // unconditional load (latency fill)
            int* nextData;
            if (actorData != 0 && (int)(actorData)->Mount != 0 &&
                (nextData = (int*)(actorData)->Mount->ActorInfo) != 0) {
                casterTargetActor = (int)((EQPMInfo*)nextData)->ActorInstance;
            }
        } else {
            casterActor = 0;
        }

        if (collidedActor == casterActor) goto done;
        if (collidedActor == casterTargetActor) goto done;

        if (g_pMissileList->is_missile_actor((T3D_tagACTORINSTANCE*)collidedActor)) goto done;   // 0x00503039

        shouldContinueCollision = 1;
        missile->HitActor((T3D_tagACTORINSTANCE*)collidedActor, 0);   // 0x00503057
    }

    missile->ActorInfo->MissileFinished = 1;
done:
    return shouldContinueCollision;
}
