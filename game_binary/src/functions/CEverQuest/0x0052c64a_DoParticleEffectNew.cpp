#include "EQ_Spell.h"
#include <stdio.h>  // sprintf (the real C runtime header)
extern const float g_0x005e8d90;   // 0x005e8d90 .rdata 999990.0f (const: the binary holds it in .rdata; defined in CEverQuest_data.cpp)
// 0x0052c64a DoParticleEffectNew
// Mac __Z19DoParticleEffectNewiiP14SpellEffectNewP8EQPlayerS2_P6_EQLOCP9EQMissilemb and PPC name it so; the old label
// (test_0x0052c64a) and file name were DoSprite_or_ParticleEffectNew.
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMissile.h"
struct ActorInfoPrototype;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct ActorInfoPrototype {
    char pad[0x3b0];
    char field_3b0;             // 0x3b0
};

#include "EQMisc.h"   // g_SpellParticleDensity, g_SpellParticleOpacity
extern "C" float g_0x007f6f6c;
extern "C" float g_0x007f6f70;
#include "EQGfx_Dx8.h"   // t3dGetHierarchicalSpriteDagByName, t3dGetHierarchicalSpriteDagByIndex, t3dParticleSystemEmitterDefData, t3dParticleSystemCreateEmitter
extern "C" __declspec(dllimport) int __cdecl g_0x007f9c30(int, int, int, float, float, Vec3, int, int, int*);

int __cdecl DoParticleEffectNew(int spellId, int effectType, SpellParticleRecord* effectData,   // 0x0052c64a
    EQPlayer* sourceEntity, EQPlayer* targetEntity, Vec3* position,
    EQMissile* missile, unsigned long effectFlags, bool skipExistingEffects)
{
    Vec3 pos;
    int effectIndex;
    int actorInstance;
    int highestEffectId;
    int effectIdentifier;
    int entityVisibilityLevel;
    char actorTagBuffer[32];
    int effectId;
    int model;
    int effectHandle;
    char dagNodeName[128];
    EQPlayer* attachmentEntity;
    int attachTarget;
    int dagNodeHandle;
    int modelInfo;
    SpellParticleSlot* slot;

    effectIdentifier = 0;
    effectHandle = 0;
    highestEffectId = 0;
    if (sourceEntity == 0 || (char)sourceEntity->Type != 0)
        entityVisibilityLevel = 1;
    else
        entityVisibilityLevel = (unsigned char)sourceEntity->Level;
    effectIndex = 0;
    slot = effectData->blocks[effectType].slots;
    do {
        effectId = slot->particleId;
        if (effectId <= 0) goto cont;
        if (skipExistingEffects) {
            if (*(float*)(effectId * 0x138 + t3dParticleSystemEmitterDefData() + 0x74) < g_0x005e8d90) goto cont;   // 0x007f9c48
        }
        if (entityVisibilityLevel < effectData->blocks[effectType].slots[effectIndex].minCasterLevel) goto cont;
        attachTarget = effectData->blocks[effectType].slots[effectIndex].attachTarget;
        attachmentEntity = 0;
        actorInstance = 0;
        dagNodeHandle = 0;
        switch (attachTarget) {
        case 3:
            {
                EQPlayer** ptp = &targetEntity;
                attachmentEntity = *ptp;
            }
            if (targetEntity == 0) goto cont;
            pos.x = attachmentEntity->Y;
            pos.y = attachmentEntity->X;
            pos.z = attachmentEntity->Z;
            if (attachmentEntity->ActorInfo != 0)
                actorInstance = (int)attachmentEntity->ActorInfo->ActorInstance;
            goto L_795;
        case 1:
            if (sourceEntity == 0) goto cont;
            {
                EQPlayer** sourcePtr = &sourceEntity;
                attachmentEntity = *sourcePtr;
            }
            pos.x = attachmentEntity->Y;
            pos.y = attachmentEntity->X;
            pos.z = attachmentEntity->Z;
            if (attachmentEntity->ActorInfo != 0)
                actorInstance = (int)attachmentEntity->ActorInfo->ActorInstance;
            goto L_795;
        case 2:
            if (missile == 0) goto cont;
            pos.x = missile->Y;
            pos.y = missile->X;
            pos.z = missile->Z;
            {
                EQPMInfo* p = missile->ActorInfo;
                if (p != 0) actorInstance = (int)p->ActorInstance;
            }
            goto L_ca09;
        default:
            goto cont;
        case 0:
            if (position == 0) goto cont;
            pos.x = position->x;
            pos.y = position->y;
            pos.z = position->z;
            goto L_795;
    L_795:
        if (attachmentEntity == 0) goto L_ca09;
        if (attachmentEntity->ActorInfo == 0) goto L_9f9;
        modelInfo = (int)attachmentEntity->ActorInfo->ModelInfo;
        model = modelInfo;
        if (modelInfo == 0) goto L_9f9;
        switch (effectData->blocks[effectType].slots[effectIndex].attachPoint) {
        case 0:
            actorInstance = 0;
            goto L_9f9;
        case 1:
            dagNodeHandle = t3dGetHierarchicalSpriteDagByIndex(*(volatile int*)&model, 0);   // 0x007f9a08
            goto L_9f9;
        case 2:
            attachmentEntity->GetActorTag(actorTagBuffer); // 0x0050845d
            {
                ActorInfoPrototype* ai = (ActorInfoPrototype*)attachmentEntity->ActorInfo->Prototype;
                if (ai == 0 || ai->field_3b0 != 1)
                    sprintf(dagNodeName, "%sCH_DAG", actorTagBuffer);  // 0x005c5f6c
                else
                    sprintf(dagNodeName, "%sCHEST_POINT_DAG", actorTagBuffer);  // 0x005c5f6c
            }
            goto dag_tail;
        case 3:
            attachmentEntity->GetActorTag(actorTagBuffer); // 0x0050845d
            sprintf(dagNodeName, "%sHEAD_POINT_DAG", actorTagBuffer);  // 0x005c5f6c
            dagNodeHandle = t3dGetHierarchicalSpriteDagByName((int)attachmentEntity->ActorInfo->ModelInfo, dagNodeName);   // 0x007f9a0c
            goto L_9e0;
        case 4:
            attachmentEntity->GetActorTag(actorTagBuffer); // 0x0050845d
            sprintf(dagNodeName, "%sL_POINT_DAG", actorTagBuffer);  // 0x005c5f6c
            dagNodeHandle = t3dGetHierarchicalSpriteDagByName((int)attachmentEntity->ActorInfo->ModelInfo, dagNodeName);   // 0x007f9a0c
            if (dagNodeHandle != 0) goto L_9f9;
            sprintf(dagNodeName, "%sSPELL_POINT_DAG", actorTagBuffer);  // 0x005c5f6c
            dagNodeHandle = t3dGetHierarchicalSpriteDagByName((int)attachmentEntity->ActorInfo->ModelInfo, dagNodeName);   // 0x007f9a0c
            goto L_9e0;
        case 5:
            attachmentEntity->GetActorTag(actorTagBuffer); // 0x0050845d
            sprintf(dagNodeName, "%sR_POINT_DAG", actorTagBuffer);  // 0x005c5f6c
            dagNodeHandle = t3dGetHierarchicalSpriteDagByName((int)attachmentEntity->ActorInfo->ModelInfo, dagNodeName);   // 0x007f9a0c
            if (dagNodeHandle != 0) goto L_9f9;
            sprintf(dagNodeName, "%sSPELL_POINT_DAG", actorTagBuffer);  // 0x005c5f6c
            dagNodeHandle = t3dGetHierarchicalSpriteDagByName((int)attachmentEntity->ActorInfo->ModelInfo, dagNodeName);   // 0x007f9a0c
            if (dagNodeHandle != 0) goto L_9f9;
            dagNodeHandle = t3dGetHierarchicalSpriteDagByIndex((int)attachmentEntity->ActorInfo->ModelInfo, 1);   // 0x007f9a08
            goto L_9f9;
        case 6:
            attachmentEntity->GetActorTag(actorTagBuffer); // 0x0050845d
            {
                ActorInfoPrototype* ai = (ActorInfoPrototype*)attachmentEntity->ActorInfo->Prototype;
                if (ai == 0 || ai->field_3b0 != 1)
                    sprintf(dagNodeName, "%sBO_L_DAG", actorTagBuffer);  // 0x005c5f6c
                else
                    sprintf(dagNodeName, "%sBOFOOTL_DAG", actorTagBuffer);  // 0x005c5f6c
            }
            goto dag_tail;
        case 7:
            attachmentEntity->GetActorTag(actorTagBuffer); // 0x0050845d
            {
                ActorInfoPrototype* ai = (ActorInfoPrototype*)attachmentEntity->ActorInfo->Prototype;
                if (ai == 0 || ai->field_3b0 != 1)
                    sprintf(dagNodeName, "%sBO_R_DAG", actorTagBuffer);  // 0x005c5f6c
                else
                    sprintf(dagNodeName, "%sBOFOOTR_DAG", actorTagBuffer);  // 0x005c5f6c
            }
        dag_tail:
            dagNodeHandle = t3dGetHierarchicalSpriteDagByName((int)attachmentEntity->ActorInfo->ModelInfo, dagNodeName);   // 0x007f9a0c
            goto L_9e0;
        case 8:
            attachmentEntity->GetActorTag(actorTagBuffer); // 0x0050845d
            sprintf(dagNodeName, "%sWEAPON_POINT_DAG", actorTagBuffer);  // 0x005c5f6c
            dagNodeHandle = t3dGetHierarchicalSpriteDagByName((int)attachmentEntity->ActorInfo->ModelInfo, dagNodeName);   // 0x007f9a0c
            goto L_9e0;
        default:
            goto cont;
        }
    L_9e0:
        if (dagNodeHandle != 0) goto L_9f9;
        dagNodeHandle = t3dGetHierarchicalSpriteDagByIndex((int)attachmentEntity->ActorInfo->ModelInfo, 0);   // 0x007f9a08
    L_9f9:
        effectIdentifier = ((int)(unsigned short)attachmentEntity->SpawnId << 16) | spellId;
        }
    L_ca09:
        {
            int r = t3dParticleSystemCreateEmitter(effectId, effectIdentifier, effectFlags,   // 0x007f9c30
                                 g_SpellParticleDensity, g_SpellParticleOpacity, pos,   // 0x007f6f6c; 0x007f6f70
                                 actorInstance, dagNodeHandle, &effectHandle);
            if (highestEffectId < r) highestEffectId = r;
        }
    cont:
        effectIndex = effectIndex + 1;
        slot++;
    } while (effectIndex < 4);
    return highestEffectId;
}
