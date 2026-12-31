#include "EQPlayer.h"
// e4 = e1 (4 real diffs at +0x7b..0x7e) with ONE change:
// a redundant same-type cast is a real IL node that lets c2 spend the deferred
// FP op as a latency filler, SPLITTING the following mov/test pair instead of
// emitting it last. Need: `mov cl; fadd st,st; test cl,cl` (original) instead
// of `mov cl; test cl,cl; fadd st,st` (mine).
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine

#include "CEverQuest.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_ShowDynamicLights



#pragma optimize("y", off)
// 0x004af2a3
void CDisplay::ChangeLight(EQPlayer* entity)
{
    if (WorldDisplayStarted != 0 && g_ShowDynamicLights != 0) {
        bool changed = false;
        int existing = (int)entity->ActorInfo->LightInfo;
        if (existing != 0) {
            DeleteLight(existing);
            entity->ActorInfo->LightInfo = (void*)(0);
            changed = true;
        }
        float hr = entity->Heading;
        hr *= 6.28f;
        hr *= 0.001953125f;
        float cosH = t3dFloatFastCosine(hr);   // 0x007f9990
        cosH += cosH;
        float sinH = t3dFloatFastSine(hr);   // 0x007f9994
        sinH = (float)(sinH + sinH);
        unsigned char lightType = entity->LightType;
        if (lightType > 0) {
            unsigned char waterType = entity->ActorInfo->BodyEnvironment;
            if (waterType != 5 && waterType != 9 && waterType != 10 && waterType != 6 && waterType != 7 && waterType != 8) {
                float z = entity->Z;
                z += 4.0f;
                int light = CreateLight(entity->LightType, 0.0f,
                    cosH + entity->Y,
                    sinH + entity->X,
                    z);
                entity->ActorInfo->LightInfo = (void*)(light);
                changed = true;
            } else {
                if (lightType == 3 || lightType == 5 || lightType == 7 || lightType >= 9) {
                    float z = entity->Z;
                    z += 4.0f;
                    int light = CreateLight(entity->LightType, 0.0f,
                        cosH + entity->Y,
                        sinH + entity->X,
                        z);
                    entity->ActorInfo->LightInfo = (void*)(light);
                }
                changed = true;
            }
        }
        if ((int)entity->ActorInfo->LightInfo == 0) {
            entity->LightType = 0;
        }
        if ((int)entity == (int)g_pControlledPlayer && changed) {
            g_pEverQuest->SendLightInfo(g_pControlledPlayer, (char)entity->LightType); // 0x005439c2
        }
    }
}
#pragma optimize("y", on)
