
// 0x004b3a84 CDisplay_GetPlayerFloorHeight
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // _imp__t3dGetRegionFromWorldAndXYZ, _imp__s3dCollideSphereWithWorld
int __cdecl CollsnCallbackForFloor(int* collisionObject, EQPlayer* playerObject, float collisionHeight);   // definer's C++ declaration; 0x004b36ba
int __cdecl FloorActorFilter(int actorId, int playerData);   // definer's C++ declaration; 0x004b38da
// g_0x005e3c94: read as 0.001f (data placement: the literal sits at 0x005e3c94)

#pragma optimize("y", off)
// 0x004b3a84
float CDisplay::GetPlayerFloorHeight(EQPlayer* entity, int worldY, float worldX, float worldZ, char resetCol)
{
    struct { int rY; float rX; float rZ; float z1; float z2; float z3;
             int pad; char cn[12]; char ci[8]; float hZ; float cY; float cX; int l8; } f;
    float ret = 0.0f;
    if (WorldDisplayStarted != 0) {
        f.rZ = worldZ;
        f.rZ += 0.5f;   // 0x005e60ec
        int actorInst = 0;
        f.rY = worldY;
        f.rX = worldX;
        f.z1 = 0.0f;
        f.z2 = 0.0f;
        f.z3 = 0.0f;
        if (_imp__t3dGetRegionFromWorldAndXYZ(World, (float*)&f.rY) != 0) {   // 0x007f9a2c
            f.cY = *(float*)&worldY;
            float radius = entity->ModelHeightOffset;
            f.cX = worldX;
            radius *= 0.25f;   // 0x005e620c
            f.l8 = 0xc6fffe00;
            *(float*)&worldY = radius;
            if (radius == 0.0f)   // 0x005e6f4c
                *(int*)&worldY = 0x3dcccccd;
            if (resetCol) {
                entity->ActorInfo->CurrentSwitch = 0;
                EQPMInfo* actor = entity->ActorInfo;
                if (actor)
                    actorInst = (int)actor->ActorInstance;
            }
            if (_imp__s3dCollideSphereWithWorld(   // 0x007f97f8
                World, RenderContext,
                (float*)&f.rY, &f.cY,
                *(float*)&worldY,
                (int)FloorActorFilter, (int)CollsnCallbackForFloor,   // 0x004b38da; 0x004b36ba
                (int)entity, (float*)f.ci, (float*)f.cn,
                &worldZ, actorInst) == 0)
            {
                return f.hZ - *(float*)&worldY + (0.001f);
            }
        }
        ret = (-1.0e+27f);   // 0x005e76f4
    }
    return ret;
}
#pragma optimize("", on)
