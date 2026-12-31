/* 0x1006c350 t3dPaintCollisionVolume: with bPaint, draws a ball at an actor's place, with the actor's scale (0x34) as its radius; its collision
   volume is not looked at. Gives 0. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "Zoneapi.h"

extern "C" int t3dPaintCollisionVolume(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* actorNumber, int bPaint)
{
    T3D_ACTORINSTANCE* actor = (T3D_ACTORINSTANCE*)world->actorInstanceList[*actorNumber];

    if (bPaint)
        renderCollisionSphere(world, context, &actor->location.position, actor->scaleFactor);
    return 0;
}
