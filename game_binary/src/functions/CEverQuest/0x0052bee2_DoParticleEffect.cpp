#include "EQ_Spell.h"
// 0x0052bee2 DoParticleEffect
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // _stricmp (the real C runtime header)
int __cdecl MakePCloudInstance(SpellEffectRecord* effectData, int effectType, int effectIndex, int particleType, float* positionPtr, unsigned long duration);   // definer's C++ declaration; 0x0052bcb0
class EQPlayer;   // GetDagName 0x0052bbcd's entity (its definer's and Mac's type)
extern "C" int  __cdecl GetDagName(EQPlayer* entity, char* tag, char* dagName, int dagIndex); // 0x0052bbcd
int __cdecl ChatPrintf(const char* fmt, ...);   // definer's C++ declaration; 0x0052440d

#include "EQGfx_Dx8.h"   // t3dBindParticleCloudSpawn, t3dGetHierarchicalSpriteDagByName, t3dGetHierarchicalSpriteDagByIndex


#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMissile.h"

#pragma optimize("y", off)
int __cdecl DoParticleEffect(int effectType, SpellEffectRecord* effectData, EQPlayer* sourceEntity, EQPlayer* targetEntity,   // 0x0052bee2
                         struct EQEffect* effect, float* customPositionPtr, int missile, unsigned long effectDuration)   // missile: an EQMissile*, or 0; on purpose an int, which the body compares with effectType and the zero cache zeroV
{
    int tempEntityPtr;
    int st_index; int st_particleCloudId; float st_position[3];
    short entityType;
    int* effectPtr[1];
    int actorTags[8];
    char dagName[128];

    int actorInstance;
    int idx0; int idx2; int idx3; int idx4;
    int idx5;
    float* cp2;
    int effectId;
    int zeroV;
    int idx1;
    int pcid1; int* pcp;
    float hgt;

    zeroV = 0;
    st_position[0] = 0.0f;
    tempEntityPtr = 0;
    st_position[1] = 0.0f;
    st_position[2] = 0.0f;
    st_particleCloudId = 0;
    entityType = 1;
    if (sourceEntity != 0 && sourceEntity->Type == 0)
        entityType = sourceEntity->Level;
    idx1 = 0; idx2 = 0; idx5 = 0;
    for (st_index = 0; st_index < 3; st_index = st_index + 1) {
        effectPtr[0] = &effectData->sub[effectType].effectType[st_index];
        if (*effectPtr[0] == -1) goto L_c631;
        {
            if (entityType < 0x27) {
                switch (st_index) {
                case 0:
                    if (entityType < 10 && effectType == 1)
                        goto L_c631;
                    break;
                case 1:
                    if (entityType < 0x18)
                        goto L_c631;
                    break;
                case 2:
                    goto L_c631;
                }
            }
            {
                char* nameStr = effectData->sub[effectType].roleName;
                int r0 = _stricmp(nameStr, "Source");  // 0x005ca3d0; 0x006125c4
                if (r0 == 0) goto L_src;
                else if (r0 != 0) {
                    int r1 = _stricmp(nameStr, "Target");  // 0x005ca3d0; 0x0060cfc4
                    if (r1 != 0) goto L_sel; else if (r1 == 0) tempEntityPtr = (int)targetEntity;
                }
                goto L_sel;
L_src:
                tempEntityPtr = (int)sourceEntity;
L_sel:;
            }
            if (tempEntityPtr == 0) {
                tempEntityPtr = (int)sourceEntity;
                if (sourceEntity == 0)
                    return 0;
            }
            while (1) {
            while (1) {
            switch (*effectPtr[0]) {
            case 0:
                ((EQPlayer*)tempEntityPtr)->GetActorTag((char*)actorTags); // 0x0050845d
                st_particleCloudId = MakePCloudInstance(effectData, effectType, st_index, 0, st_position, effectDuration);   // 0x0052bcb0
                if ((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo != 0 && st_particleCloudId != 0) {
                    sprintf(dagName, "%sL_POINT_DAG", (char*)actorTags);  // 0x005c5f6c; 0x00604fc0
                    effectId = t3dGetHierarchicalSpriteDagByName((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, dagName);   // 0x007f9a0c
                    if (effectId == 0) {
                        sprintf(dagName, "%sSPELL_POINT_DAG", (char*)actorTags);  // 0x005c5f6c; 0x00612598
                        effectId = t3dGetHierarchicalSpriteDagByName((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, dagName);   // 0x007f9a0c
                        if (effectId == 0 &&
                            (effectId = t3dGetHierarchicalSpriteDagByIndex((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, effectId)) == 0)   // 0x007f9a08
                            goto L_c572;
                    }
                    t3dBindParticleCloudSpawn(st_particleCloudId, effectId);   // 0x007f9894
                }
L_c572:
                st_particleCloudId = MakePCloudInstance(effectData, effectType, st_index, 0, st_position, effectDuration);   // 0x0052bcb0
                if ((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo != 0 && st_particleCloudId != 0) {
                    sprintf(dagName, "%sR_POINT_DAG", (char*)actorTags);  // 0x005c5f6c; 0x00604fd0
                    effectId = t3dGetHierarchicalSpriteDagByName((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, dagName);   // 0x007f9a0c
                    if (effectId == 0) {
                        sprintf(dagName, "%sSPELL_POINT_DAG", (char*)actorTags);  // 0x005c5f6c; 0x00612598
                        effectId = t3dGetHierarchicalSpriteDagByName((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, dagName);   // 0x007f9a0c
                        if (effectId == 0 &&
                            (effectId = t3dGetHierarchicalSpriteDagByIndex((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, 1)) == 0)   // 0x007f9a08
                            goto L_c631;
                    }
                    { t3dBindParticleCloudSpawn(st_particleCloudId, effectId); goto L_c631; }   // 0x007f9894
                }
                goto L_c631;

            case 1: {
                if (customPositionPtr != 0) {
                    st_position[0] = customPositionPtr[0];
                    st_position[1] = customPositionPtr[1];
                    st_position[2] = customPositionPtr[2];
                } else {
                    st_position[0] = 0.0f;
                    st_position[1] = 0.0f;
                    st_position[2] = 0.0f;
                }
                idx1 = st_index;
                st_particleCloudId = MakePCloudInstance(effectData, effectType, idx1, 5, st_position, effectDuration);   // 0x0052bcb0
                if (st_particleCloudId != zeroV) {
                    if (missile != effectType) { if (missile == zeroV) goto L_c1a; } else { if (missile == zeroV) goto L_c1a; }
                    if (((EQMissile*)missile)->ActorInfo == 0 ||
                        (actorInstance = (int)((EQMissile*)missile)->ActorInfo->ActorInstance) == 0) {
L_c1a:
                        if (customPositionPtr == 0 && tempEntityPtr != zeroV) {
                            ((EQPlayer*)tempEntityPtr)->GetActorTag((char*)actorTags); // 0x0050845d
                            if ((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo != zeroV) {
                                GetDagName((EQPlayer*)tempEntityPtr, (char*)actorTags, dagName,   // 0x0052bbcd
                                             effectData->sub[effectType].attachmentType[idx1]);
                                effectId = t3dGetHierarchicalSpriteDagByName((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, dagName);   // 0x007f9a0c
                                if (effectId != zeroV ||
                                    (effectId = t3dGetHierarchicalSpriteDagByIndex((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, effectId)) != 0)   // 0x007f9a08
                                    { t3dBindParticleCloudSpawn(st_particleCloudId, effectId); goto L_c631; }   // 0x007f9894
                                ChatPrintf("***DAG Error DAG = %08x", effectId);   // 0x0052440d; 0x006125ac
                            }
                        }
                    } else {
                        pcp = &st_particleCloudId; pcid1 = *pcp;
                        t3dBindParticleCloudSpawn(pcid1, actorInstance);   // 0x007f9894
                        for (int k = 0; k < 3; k++) {
                            if (((EQMissile*)missile)->ActorInfo->ParticleClouds[k] == zeroV)
                                ((EQMissile*)missile)->ActorInfo->ParticleClouds[k] = pcid1;
                        }
                    }
                }
                goto L_c631; }

            case 2:
                if (customPositionPtr != 0) {
                    st_position[0] = customPositionPtr[0];
                    st_position[1] = customPositionPtr[1];
                    st_position[2] = customPositionPtr[2];
                } else {
                    if (missile != zeroV) {
                        st_position[0] = ((EQMissile*)missile)->Y;
                        st_position[1] = ((EQMissile*)missile)->X;
                        st_position[2] = ((EQMissile*)missile)->Z;
                    } else if (tempEntityPtr != zeroV) {
                        st_position[0] = ((EQPlayer*)tempEntityPtr)->Y;
                        st_position[1] = ((EQPlayer*)tempEntityPtr)->X;
                        st_position[2] = ((EQPlayer*)tempEntityPtr)->Z;
                    } else {
                        st_position[0] = 0.0f;
                        st_position[1] = 0.0f;
                        st_position[2] = 0.0f;
                    }
                }
                ((EQPlayer*)tempEntityPtr)->GetActorTag((char*)actorTags); // 0x0050845d
                idx2 = st_index;
                st_particleCloudId = MakePCloudInstance(effectData, effectType, idx2, 1, st_position, effectDuration);   // 0x0052bcb0
L_c2dag:
                if ((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo != zeroV) {
                    GetDagName((EQPlayer*)tempEntityPtr, (char*)actorTags, dagName,   // 0x0052bbcd
                                 effectData->sub[effectType].attachmentType[idx2]);
                    effectId = t3dGetHierarchicalSpriteDagByName((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, dagName);   // 0x007f9a0c
                    if (effectId == zeroV)
                        effectId = t3dGetHierarchicalSpriteDagByIndex((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, effectId);   // 0x007f9a08
                    if (st_particleCloudId != zeroV && effectId != zeroV && customPositionPtr == 0)
                        { t3dBindParticleCloudSpawn(st_particleCloudId, effectId); goto L_c631; }   // 0x007f9894
                }
                goto L_c631;

            case 3:
                if (customPositionPtr == 0) {
                    if (missile != zeroV) {
                        st_position[0] = ((EQMissile*)missile)->Y;
                        st_position[1] = ((EQMissile*)missile)->X;
                        st_position[2] = ((EQMissile*)missile)->Z;
                    } else {
                        if (tempEntityPtr == zeroV) goto L_c631;
                        st_position[0] = ((EQPlayer*)tempEntityPtr)->Y;
                        st_position[1] = ((EQPlayer*)tempEntityPtr)->X;
                        st_position[2] = ((EQPlayer*)tempEntityPtr)->Z;
                    }
                    idx3 = st_index;
                    hgt = st_position[2];
                    if (effectData->sub[effectType].spawnNormal[idx3 * 3 + 2] < 0.0f)   // 0x005e6f4c
                        st_position[2] = hgt + 10.0f;   // 0x005e6f58
                    else
                        st_position[2] = g_pDisplay->GetFloorHeight(st_position[0], st_position[1], st_position[2]); // 0x004b395c
                } else {
                    st_position[0] = customPositionPtr[0];
                    st_position[1] = customPositionPtr[1];
                    st_position[2] = customPositionPtr[2];
                    idx3 = st_index;
                }
                st_particleCloudId = MakePCloudInstance(effectData, effectType, idx3, 3, st_position, effectDuration);   // 0x0052bcb0
                goto L_c631;

            case 4:
                if (customPositionPtr == 0) {
                    if (missile != zeroV) {
                        st_position[0] = ((EQMissile*)missile)->Y;
                        st_position[1] = ((EQMissile*)missile)->X;
                        st_position[2] = ((EQMissile*)missile)->Z;
                    } else {
                        if (tempEntityPtr == zeroV) goto L_c631;
                        st_position[0] = ((EQPlayer*)tempEntityPtr)->Y;
                        st_position[1] = ((EQPlayer*)tempEntityPtr)->X;
                        st_position[2] = ((EQPlayer*)tempEntityPtr)->Z;
                    }
                    idx4 = st_index;
                    hgt = st_position[2];
                    if (effectData->sub[effectType].spawnNormal[idx4 * 3 + 2] < 0.0f)   // 0x005e6f4c
                        st_position[2] = hgt + 10.0f;   // 0x005e6f58
                    else
                        st_position[2] = g_pDisplay->GetFloorHeight(st_position[0], st_position[1], st_position[2]); // 0x004b395c
                } else {
                    st_position[0] = customPositionPtr[0];
                    st_position[1] = customPositionPtr[1];
                    st_position[2] = customPositionPtr[2];
                    idx4 = st_index;
                }
                st_particleCloudId = MakePCloudInstance(effectData, effectType, idx4, 4, st_position, effectDuration);   // 0x0052bcb0
                break;

            case 5:
                if (customPositionPtr != 0) {
                    st_position[0] = customPositionPtr[0];
                    st_position[1] = customPositionPtr[1];
                    st_position[2] = customPositionPtr[2];
                    idx5 = st_index;
                } else {
                    if (missile != zeroV) {
                        st_position[0] = ((EQMissile*)missile)->Y;
                        st_position[1] = ((EQMissile*)missile)->X;
                        st_position[2] = ((EQMissile*)missile)->Z;
                    } else {
                        if (tempEntityPtr == zeroV) goto L_c631;
                        st_position[0] = ((EQPlayer*)tempEntityPtr)->Y;
                        st_position[1] = ((EQPlayer*)tempEntityPtr)->X;
                        st_position[2] = ((EQPlayer*)tempEntityPtr)->Z;
                    }
                    hgt = st_position[2];
                    if (effectData->sub[effectType].spawnNormal[st_index * 3 + 2] < 0.0f)   // 0x005e6f4c
                        st_position[2] = hgt + 10.0f;   // 0x005e6f58
                    else
                        st_position[2] = g_pDisplay->GetFloorHeight(st_position[0], st_position[1], st_position[2]); // 0x004b395c
                    idx5 = st_index;
                }
                st_particleCloudId = MakePCloudInstance(effectData, effectType, idx5, 6, st_position, effectDuration);   // 0x0052bcb0
                if (missile == zeroV) {
                    ((EQPlayer*)tempEntityPtr)->GetActorTag((char*)actorTags); // 0x0050845d
                    st_particleCloudId = MakePCloudInstance(effectData, effectType, idx5, 6, st_position, effectDuration);   // 0x0052bcb0
                    if ((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo != zeroV) {
                        GetDagName((EQPlayer*)tempEntityPtr, (char*)actorTags, dagName,   // 0x0052bbcd
                                     effectData->sub[effectType].attachmentType[idx5]);
                        effectId = t3dGetHierarchicalSpriteDagByName((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, dagName);   // 0x007f9a0c
                        if (effectId == zeroV)
                            effectId = t3dGetHierarchicalSpriteDagByIndex((int)((EQPlayer*)tempEntityPtr)->ActorInfo->ModelInfo, effectId);   // 0x007f9a08
                        if (st_particleCloudId != zeroV && effectId != zeroV && customPositionPtr == 0)
                            { t3dBindParticleCloudSpawn(st_particleCloudId, effectId); goto L_c631; }   // 0x007f9894
                    }
                }
                goto L_STUB;
            }
            break;
            }
            goto L_c631;
L_STUB:
            break;
            }
        }
        goto L_c631;
L_c625:
        t3dBindParticleCloudSpawn(st_particleCloudId, effectId);   // 0x007f9894
L_c631:
        zeroV = 0;
    }
    return st_particleCloudId;
}
#pragma optimize("", on)









