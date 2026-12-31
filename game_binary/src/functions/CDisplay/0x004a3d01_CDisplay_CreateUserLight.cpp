#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQGfx_Dx8.h"   // t3dCreateLight, t3dCreatePointLightEx, t3dSetPointLightStaticSceneInfluenceFlag, ...
// 0x004a3d01 CDisplay_CreateUserLight

#pragma optimize("y", off)
// 0x004a3d01
int CDisplay::CreateUserLight(int lightType, EQPlayer* entity, short radius) {
    float pos[3];
    int light = t3dCreateLight(World, lightType);   // 0x007f98c4
    pos[0] = entity->Y;
    pos[1] = entity->X;
    pos[2] = entity->Z;
    int result = t3dCreatePointLightEx(World, light, pos, (float)(int)radius, 1);   // 0x007f98d0
    t3dSetPointLightStaticSceneInfluenceFlag(result);   // 0x007f9b80
    t3dSetPointLightDynamicSceneInfluenceFlag(result);   // 0x007f9b78
    return result;
}
#pragma optimize("y", on)
