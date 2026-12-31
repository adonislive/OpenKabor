/* 0x1000d700 t3dGetActorRenderVolume: gives the actor's render volume. An actor without one gets a sphylinder first, with its scale as the
   height and twice that as the radius. */
#include "Actor.h"

Volume* __cdecl t3dGetActorRenderVolume(T3D_ACTORINSTANCE* actor)   /* 0x1000d700 */
{
    if (!actor->renderVolume) {
        float scale = actor->scaleFactor;

        actor->renderVolume = (Volume*)t3dCreateSphylinder(scale, scale + scale);
    }
    return actor->renderVolume;
}
