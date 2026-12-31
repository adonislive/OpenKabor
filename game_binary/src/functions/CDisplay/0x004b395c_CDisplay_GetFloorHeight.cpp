extern const float g_0x005e85f0;   // 0x005e85f0 .rdata -2000.0f (const: the binary holds it in .rdata; defined in CDisplay_data.cpp)
// 0x004b395c CDisplay::GetFloorHeight  __thiscall, RET 0xc (3 float params), returns float
// this=ESI (/Os), callee-saved EBX/ESI/EDI, zero cache EDI
// FLDZ pre-load: float ret=0.0f; if(field!=0){body} return ret
// FLD/FADD order: z=posZ; z+=0.5

#include "CDisplay.h"

#include "EQGfx_Dx8.h"   // s3dCollideSphereWithWorld
int __cdecl FloorActorFilter(int, int);   // 0x004b38da, the definer's declaration (?FloorActorFilter@@YAHHH@Z)
// g_0x005e3c94: read as 0.001f (data placement: the literal sits at 0x005e3c94)
int __cdecl CollsnCallbackForFloor(int* collisionObject, EQPlayer* playerObject, float collisionHeight);   // definer's C++ declaration; 0x004b36ba

#pragma optimize("y", off)



// 0x004b395c
float CDisplay::GetFloorHeight(float a, float b, float c)
{
    float worldPos[7];
    float collisionNormal[3];
    float collisionInfo[3];
    float sphere[3];
    float ret = 0.0f;

    if (WorldDisplayStarted != 0)
    {
        worldPos[0] = a;
        worldPos[1] = b;
        worldPos[2] = c;
        worldPos[2] += 0.5f;   // 0x005e60ec
        worldPos[3] = 0.0f;
        worldPos[4] = 0.0f;
        worldPos[5] = 0.0f;

        if (_imp__t3dGetRegionFromWorldAndXYZ(World, worldPos) != 0)   // 0x007f9a2c
        {
            sphere[0] = a;
            sphere[1] = b;
            sphere[2] = -2000.0f;
            int hit = s3dCollideSphereWithWorld(World, RenderContext, worldPos, sphere,   // 0x007f97f8
                         *(float*)(CollisionSphere + 8),
                         (int)FloorActorFilter, (int)CollsnCallbackForFloor, 0, collisionInfo, collisionNormal, &c, 0);   // 0x004b38da; 0x004b36ba
            if (hit == 0)
            {
                if (collisionInfo[2] <= g_0x005e85f0)
                {
                    sphere[0] = a;
                    sphere[1] = b;
                    sphere[2] = -32767.0f;
                    hit = s3dCollideSphereWithWorld(World, RenderContext, worldPos, sphere,   // 0x007f97f8
                                 *(float*)(CollisionSphere + 8),
                                 (int)FloorActorFilter, (int)CollsnCallbackForFloor, 0, collisionInfo, collisionNormal, &c, 0);   // 0x004b38da; 0x004b36ba
                    if (hit != 0)
                        goto fail;
                }
                ret = collisionInfo[2] - CollisionSphereRadius + (0.001f);
                goto done;
            }
        }
fail:
        ret = (-1.0e+27f);   // 0x005e76f4
    }
done:
    return ret;
}
