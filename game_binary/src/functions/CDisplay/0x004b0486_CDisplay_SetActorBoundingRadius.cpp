#include "EQGfx_Dx8.h"   // t3dComputeActorDefinitionBoundingRadius, t3dSetActorBoundingRadius, t3dUpdateTouchedRegions

// 0x004b0486 CDisplay_SetActorBoundingRadius
#include "CDisplay.h"
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10




#pragma optimize("y", off)
// 0x004b0486
float CDisplay::SetActorBoundingRadius(int actor, float radiusMult, float minRadius) {
    float boundingRadius = 0.0f;
    if (actor == 0) {
        fdebug((const char*)((int)"current actor is NULL in SetActorBoundingRadius()!!\n"));   // 0x00564b10; 0x006050b8
    } else {
        t3dComputeActorDefinitionBoundingRadius(*(int*)(actor + 0x64), &boundingRadius);   // 0x007f97dc
        if (minRadius > boundingRadius)
            boundingRadius = minRadius;
        if (radiusMult > 1.0f)   // 0x005e780c
            boundingRadius *= radiusMult;
        t3dSetActorBoundingRadius(actor, boundingRadius, 0);   // 0x007f9ab8
        t3dUpdateTouchedRegions(World, actor, *(int*)(actor + 0x28));   // 0x007f9bcc
    }
    return boundingRadius;
}
#pragma optimize("y", on)
