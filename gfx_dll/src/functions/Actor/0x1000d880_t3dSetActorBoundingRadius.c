/* 0x1000d880 t3dSetActorBoundingRadius: sets the radius of the sphere round the actor. With rescale, its scale changes in proportion, or becomes
   the radius when that was 0 before. Gives 0. */
#include "Actor.h"

/* The compiler treats the first function of a file differently: it copies a shared end into the branches. This one was not the first
   in its file, so an empty function stands in front of it; the linker leaves it out. */
__inline void notFirst(void) { }
extern void notFirst(void);

int __cdecl t3dSetActorBoundingRadius(T3D_ACTORINSTANCE* actor, float radius, int rescale)   /* 0x1000d880 */
{
    if (rescale) {
        if (actor->boundingRadius == 0.0f)
            actor->scaleFactor = radius;
        else
            actor->scaleFactor = radius / actor->boundingRadius * actor->scaleFactor;
        actor->flags |= 0x20000000;   /* its matrices are to be made again */
    }
    actor->boundingRadius = radius;
    return 0;
}
