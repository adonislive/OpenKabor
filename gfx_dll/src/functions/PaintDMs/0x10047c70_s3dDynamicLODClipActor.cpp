/* 0x10047c70 s3dDynamicLODClipActor (named as in the Mac and PPC clients, isSpriteOutsideViewingDistance here before): when the detail
   is set by the distance (bDynamicLODOn 0x103cb824, set by s3dSetDynamicLOD 0x10047c50), finds the actor's depth in the view and gives
   1 when it is at least 400 away and its distance past the start (fStartLODDistance 0x100f63e0), divided by its size (the context's
   cotangentX times the actor's boundingRadius and scaleFactor), is more than 25; else 0. _t3dPaintHierarchicalSprite 0x100442b0 then
   skips the actor. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
}

extern "C" {
extern int bDynamicLODOn;                    /* 0x103cb824: 1: the detail is set by the distance */
extern float fStartLODDistance;   /* 0x100f63e0 */
}

extern "C" int s3dDynamicLODClipActor(T3D_ACTORINSTANCE* actor, T3D_RENDERCONTEXT* context)
{
    float distance;

    if (bDynamicLODOn == 1) {   /* 0x103cb824 */
        distance = (context->minusCameraZ + actor->location.position.z) * context->worldToEye[2][2]
            + (context->minusCameraY + actor->location.position.y) * context->worldToEye[1][2]
            + (context->minusCameraX + actor->location.position.x) * context->worldToEye[0][2];
        if (distance < 400.0f)
            return 0;
        if ((distance - fStartLODDistance) / (context->cotangentX * actor->boundingRadius * actor->scaleFactor) > 25.0f)   /* 0x100f63e0 */
            return 1;
    }
    return 0;
}
