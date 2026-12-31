
// 0x004b3b8a CDisplay_GetCeilingHeight
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // _imp__t3dGetRegionFromWorldAndXYZ, _imp__s3dCollideSphereWithWorld
// The two collision callbacks passed below, by symbol (were raw numbers: no relocation)
extern "C" int __cdecl ReturnZero();   // 0x00413b14 (defined in CChatWindow/0x00413b14_CChatWindow_Draw.cpp, a fold of CChatWindow::Draw)
int __cdecl DefaultCollsnCallback(int*);          // 0x004b37c7 (CDisplay/)


struct CeilWorldData_gch {
    float y, x, z;
    float dirY, dirX, dirZ;
    float extra;
    float collisionNormal[3];
    float collisionResult[3];
    float rayEndY, rayEndX, maxDist;
};



#pragma optimize("y", off)

// 0x004b3b8a
float CDisplay::GetCeilingHeight(float posY, float posX, float posZ, float scale)
{
    CeilWorldData_gch wd;

    float result = 0.0f;
    if (WorldDisplayStarted != 0) {
        wd.y = posY;
        wd.x = posX;
        wd.dirY = 0.0f;
        wd.z = posZ;
        wd.dirX = 0.0f;
        wd.dirZ = 0.0f;

        if (_imp__t3dGetRegionFromWorldAndXYZ(World, &wd.y)) {  // 0x007f9a2c
            wd.rayEndY = posY;
            wd.maxDist = 32767.0f;
            wd.rayEndX = posX;
            float radius = scale * *(float*)(CollisionSphere + 8);
            *(float*)((char*)&wd + 72) = radius;
            if (_imp__s3dCollideSphereWithWorld(  // 0x007f97f8
                    World, RenderContext, &wd.y, &wd.rayEndY,
                    radius,
                    (int)ReturnZero, (int)DefaultCollsnCallback, 0,   // 0x00413b14, 0x004b37c7
                    wd.collisionResult, wd.collisionNormal, &posZ, 0) == 0) {
                result = wd.collisionResult[2] + *(float*)((char*)&wd + 72);
                goto done;
            }
        }
        result = (-1.0e+27f);   // 0x005e76f4
    }
done:
    return result;
}
