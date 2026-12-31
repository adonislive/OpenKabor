#include "CDisplay.h"
#include "EQ_Spell.h"
class EQPlayer;
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
extern "C" const double g_0x005e7950;   // 0x005e7950 (the one definition: EQ_Main_data.cpp)
#include <math.h>  // fabs (the real C runtime header)
// 0x004bf8a7 EQ_Character_DoFishingEvent

#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine

#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
extern "C" SpellEffectRecord g_0x0063dec8[];   // the 256 records (EQ_Spell::OldParticleEffect points into them)
int __cdecl DoParticleEffect(int effectType, SpellEffectRecord* effectData, EQPlayer* sourceEntity, EQPlayer* targetEntity, struct EQEffect* effect, float* customPositionPtr, int actorPtr, unsigned long effectDuration);   // definer's C++ declaration; 0x0052bee2


#include "StringTable.h"

#include "CEverQuest.h"

#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
extern "C" char strings_HookXyzMyZTopZDiffZ[];   // 0x006066e0
// 0x004bf8a7

void EQ_Character::DoFishingEvent()
{
    int object = (int)SpawnInfo;
    if (object == 0)
        return;
    if ((int)((EQPlayer*)object)->ActorInfo == 0)
        return;

    if (g_0x005e7950 < fabs(((EQPlayer*)object)->MovementSpeed)) {  // 0x005c92f7
        if (g_SkillInUse == SKILL_FISHING)   // 0x007989e2
            g_SkillInUse |= 0xffff;   // 0x007989e2
        SpawnInfo->ActorInfo->FishingEvent = 0;
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString((unsigned long)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(STR_FISHING_STOP)))))))))))), 0)), 0x10e, 1); // 0x007f9490; 0x00550efe
        return;
    }

    object = (int)SpawnInfo->ActorInfo;
    if (g_pDisplay->GameTimeMs < ((EQPMInfo*)object)->FishingTimer)
        return;

    unsigned char fishingEvent = ((EQPMInfo*)object)->FishingEvent;
    switch (fishingEvent) {
    case 1:
        {
            int randomValue = RandNbr();
            float rf = (float)(randomValue % 0x11 + 0x10);
            float fishingX = t3dFloatFastCosine(SpawnInfo->Heading) * rf   // 0x007f9990
                           + SpawnInfo->Y;
            float fishingY = t3dFloatFastSine(SpawnInfo->Heading) * rf   // 0x007f9994
                           + SpawnInfo->X;
            float waterSurfaceHeight = g_pDisplay->GetFloorHeight(fishingX, fishingY, SpawnInfo->Z) + 3.0f; // 0x004b395c
            float dist = g_pDisplay->FindZoneTopZ(fishingX, fishingY, waterSurfaceHeight); // 0x004b3e35
            EQPlayer* spawn = SpawnInfo;
            float t = spawn->Z - dist;
            float heightDifference = (t < 0.0f) ? -t : t;
            EQTRACE((int)strings_HookXyzMyZTopZDiffZ, fishingX, fishingY, waterSurfaceHeight, spawn->Z, dist, heightDifference);   // 0x00402314; 0x006066e0
            if (heightDifference <= 30.0f) {
                unsigned char env = g_pDisplay->GetEnvironment(fishingX, fishingY, waterSurfaceHeight, 0); // 0x004b3eeb
                if (env != 0 && env != 3 && env != 7) {
                    if (dist != -1e27f) {
                        float splash[3];
                        splash[0] = fishingX;
                        splash[1] = fishingY;
                        splash[2] = dist;
                        DoParticleEffect(2, &g_0x0063dec8[61], SpawnInfo, 0, 0, (float*)((int)splash), 0, 500);   // 0x0052bee2; record 61 = 0x00667810, the splash
                        g_pDisplay->PlaySoundAtLocation(fishingX, fishingY, dist, 99); // 0x004afb26
                    }
                    SpawnInfo->ActorInfo->FishingEvent = 6;
                    SpawnInfo->ActorInfo->FishingTimer = EqGetTime() + 0x2328;
                    return;
                }
            }
        }
        break;
    case 2:
        goto LAB_997;
    case 3:
        goto LAB_997;
    case 4:
        goto LAB_997;
    case 5:
        goto LAB_997;
    case 6:
        break;
    default:
        EQTRACE((int)(strings_HookXyzMyZTopZDiffZ + 60), fishingEvent);   // 0x00402314; 0x0060671c
        break;
    }

    if (g_SkillInUse == SKILL_FISHING)   // 0x007989e2
        g_SkillInUse |= 0xffff;   // 0x007989e2
    object = (int)SpawnInfo->ActorInfo;
LAB_997:
    ((EQPMInfo*)object)->FishingEvent = 0;
}
