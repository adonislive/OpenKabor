/* 0x1000e6f0 t3dSetActorSurfacePitchType: sets how the actor tilts to the surface it hit (s3dReorientActorFromCollision 0x10001b60): 0 not
   at all, 1 it stands level, 2 its pitch follows the surface, 3 its pitch and its roll. Gives 0, or -49858 for another number. */
#include "Actor.h"

int __cdecl t3dSetActorSurfacePitchType(T3D_ACTORINSTANCE* actor, unsigned int type)   /* 0x1000e6f0 */
{
    if (type <= 3) {
        actor->surfacePitchType = type;
        return 0;
    }
    return -49858;
}
