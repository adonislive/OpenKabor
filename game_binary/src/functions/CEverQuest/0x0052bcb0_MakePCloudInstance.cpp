#include "CDisplay.h"
#include "EQ_Spell.h"
// 0x0052bcb0 MakePCloudInstance __cdecl
// int MakePCloudInstance(SpellEffectRecord* effectData, int effectType, int effectIndex,
//                        int particleType, float* positionPtr, unsigned long duration)

extern "C" int  g_0x00795300;   // particle-cloud id array base

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (variadic: prevents cleanup combining) -- own pick-any copy
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
#include "EQGfx_Dx8.h"   // t3dCreateParticleCloud, t3dSetPCloudBlitsprite, t3dSetPCloudGravity, t3dSetPCloudSpawnNormal, t3dSetPCloudSpawnRadius, t3dSetPCloudSpawnAngle, t3dSetPCloudSpawnLifespan, t3dSetPCloudSpawnVelocity, t3dSetPCloudSpawnRate, t3dSetPCloudSpawnScale, t3dSetPCloudColor, t3dSetPCloudDuration




// 0x0052bcb0 MakePCloudInstance
int __cdecl MakePCloudInstance(SpellEffectRecord* effectData, int effectType, int effectIndex, int particleType, float* positionPtr, unsigned long duration)   // 0x0052bcb0
{
    int slot = (&g_0x00795300)[particleType];
    if (slot == 0) {
        EQTRACE("particledef for %d is NULL!\n", particleType);   // 0x00402314; 0x00612578
        fdebug("particledef for %d is NULL!\n", particleType);   // 0x00564b10; 0x00612578
        return 0;
    }

    int cloudId = t3dCreateParticleCloud(g_pDisplay->World, slot, positionPtr, 0, 0);   // 0x007f98cc
    if (cloudId != 0) {
        int dictionaryPtr = _imp__t3dGetPointerFromDictionary(   // 0x007f9a24
                g_pDisplay->World,
                effectData->sub[effectType].blitSprite[effectIndex]
                + (int)((char*)&effectType - (char*)&effectType));
        if (dictionaryPtr != 0) {
            t3dSetPCloudBlitsprite(g_pDisplay->World, cloudId, dictionaryPtr);   // 0x007f9b44
        }

        int m = effectType * 0xe8;
        int arrayIndex = (m ? m : m) + effectIndex;   // sub[effectType].X[effectIndex] for every 4-byte array below, read as sub[0].X[arrayIndex] on purpose (measured): sub[effectType].X[effectIndex], or a SpellEffectRecordSub* to sub[effectType], changes the code -- this one shared index is what keeps it
        float effectValue = effectData->sub[0].gravity[arrayIndex];
        if (effectValue != 0.0f) {
            t3dSetPCloudGravity(cloudId, effectValue);   // 0x007f9b58
        }

        if (effectData->sub[effectType].spawnNormal[effectIndex * 3] != 0.0f ||
            effectData->sub[effectType].spawnNormal[effectIndex * 3 + 1] != 0.0f ||
            effectData->sub[effectType].spawnNormal[effectIndex * 3 + 2] != 0.0f) {
            t3dSetPCloudSpawnNormal(cloudId, &effectData->sub[effectType].spawnNormal[effectIndex * 3]);   // 0x007f9b64
        }

        float fieldValue;
        fieldValue = effectData->sub[0].spawnRadius[arrayIndex];
        if (fieldValue != 0.0f) {
            t3dSetPCloudSpawnRadius(cloudId, fieldValue);   // 0x007f9b68
        }
        fieldValue = effectData->sub[0].spawnAngle[arrayIndex];
        if (fieldValue != 0.0f) {
            t3dSetPCloudSpawnAngle(cloudId, fieldValue);   // 0x007f9b5c
        }

        int timeMs;
        timeMs = effectData->sub[0].lifespanMs[arrayIndex];
        if (timeMs != 0) {
            t3dSetPCloudSpawnLifespan(cloudId, timeMs);   // 0x007f9b60
        }

        fieldValue = effectData->sub[0].spawnVelMul[arrayIndex];
        if (fieldValue != 0.0f) {
            t3dSetPCloudSpawnVelocity(cloudId, fieldValue);   // 0x007f9b74
        }

        timeMs = effectData->sub[0].spawnRateMs[arrayIndex];
        if (timeMs != 0) {
            t3dSetPCloudSpawnRate(cloudId, timeMs);   // 0x007f9b6c
        }

        fieldValue = effectData->sub[0].spawnScale[arrayIndex];
        if (fieldValue != 0.0f) {
            t3dSetPCloudSpawnScale(cloudId, fieldValue);   // 0x007f9b70
        }

        if (effectData->sub[0].colorBGRA[arrayIndex][2] != 0 ||
            effectData->sub[0].colorBGRA[arrayIndex][1] != 0 ||
            effectData->sub[0].colorBGRA[arrayIndex][0] != 0) {
            t3dSetPCloudColor(cloudId, effectData->sub[0].colorBGRA[arrayIndex]);   // 0x007f9b48
        }

        if (duration != 0) {
            t3dSetPCloudDuration(g_pDisplay->World, cloudId, duration);   // 0x007f9b54
        }
    }
    return cloudId;
}
