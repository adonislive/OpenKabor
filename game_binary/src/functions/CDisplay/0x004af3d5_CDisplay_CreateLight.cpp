#include "EQGfx_Dx8.h"   // t3dCreateLight, t3dCreatePointLightEx, t3dSetPointLightStaticSceneInfluenceFlag, t3dSetPointLightDynamicSceneInfluenceFlag
// 0x004af3d5 CDisplay_CreateLight
#include "CDisplay.h"


#include "CEverQuest.h"



#pragma optimize("y", off)
// 0x004af3d5
int CDisplay::CreateLight(unsigned char lightType, float radius, float posX, float posY, float posZ)
{
    int lightHandle = 0;
    if (WorldDisplayStarted != 0) {
        int* lightConfigPtr;
        float value;
        switch (lightType) {
        case 0:
            lightConfigPtr = &MyLightDefinition;
            break;
        case 1:
            lightConfigPtr = &CandleLight;
            if (radius == 0.0f) { value = 25.0f; goto LAB_40e; }
            break;
        case 2:
            lightConfigPtr = &TorchLight;
            if (radius == 0.0f) { value = 100.0f; goto LAB_40e; }
            break;
        case 3:
        case 9:
            lightConfigPtr = &MagicTorchLight;
            if (radius == 0.0f) { value = 100.0f; goto LAB_40e; }
            break;
        case 4:
            lightConfigPtr = &SmallLanternLight;
            goto LAB_4e7;
        case 5:
        case 10:
            lightConfigPtr = &SmallMagicLight;
            goto LAB_4e7;
        case 6:
            lightConfigPtr = &LargeLanternLight;
            if (radius == 0.0f) { value = 200.0f; goto LAB_40e; }
            break;
        case 7:
        case 11:
            lightConfigPtr = &LargeMagicLight;
            if (radius == 0.0f) { value = 200.0f; goto LAB_40e; }
            break;
        case 8:
            lightConfigPtr = &LargeLanternLight;
            if (radius == 0.0f) { value = 400.0f; goto LAB_40e; }
            break;
        case 12:
        case 14:
            lightConfigPtr = &RedLight;
            goto LAB_4e7;
        case 13:
        case 15:
            lightConfigPtr = &BlueLight;
LAB_4e7:
            if (radius == 0.0f) { value = 150.0f; goto LAB_40e; }
            break;
        default:
            return 0;
        }
        value = radius;
LAB_40e:
        if (*lightConfigPtr != 0) {
            float maxR = g_pEverQuest->GetMaxLightRadius(); // 0x005263a1
            if (value > maxR)
                value = maxR;
            int tempLightId = t3dCreateLight(World, *lightConfigPtr);   // 0x007f98c4
            if (tempLightId != 0) {
                float pos[3];
                pos[0] = posX;
                pos[1] = posY;
                pos[2] = posZ;
                lightHandle = t3dCreatePointLightEx(World, tempLightId, pos, value, 1);   // 0x007f98d0
                t3dSetPointLightStaticSceneInfluenceFlag(lightHandle);   // 0x007f9b80
                t3dSetPointLightDynamicSceneInfluenceFlag(lightHandle);   // 0x007f9b78
            }
        }
    }
    return lightHandle;
}
#pragma optimize("y", on)
