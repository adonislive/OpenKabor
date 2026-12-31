/* 0x1000d6e0 t3dGetActorRenderVolumeType: gives the type of the actor's render volume; 0x2c, a sphylinder, when it has none. */
#include "Actor.h"

int __cdecl t3dGetActorRenderVolumeType(T3D_ACTORINSTANCE* actor)   /* 0x1000d6e0 */
{
    if (actor->renderVolume)
        return actor->renderVolume->type;
    return 0x2c;
}
