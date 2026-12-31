/* 0x1000d730 t3dSetActorRenderVolume: gives the actor a copy of a sphere or a sphylinder as its render volume, in place of the one it had, which
   is freed; the actor's scale and bounding radius become the volume's radius. 0 for the volume: none, and both are 0. An empty object: none,
   and both stay. Gives 0, or -49858 for a volume of another type; -49855 would be for no memory, but t3dAllocateMemory 0x10081140 ends the
   program then. Flag 0x20000000 (the actor's matrices are to be made again) is set once, after the switch and only when nothing
   failed: the compiler copies that end into every path. */
#include "Actor.h"

int __cdecl t3dSetActorRenderVolume(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, Volume* volume)   /* 0x1000d730 */
{
    int result = 0;
    Volume* copy;

    if (!volume) {
        t3dDestroyVolume(world, actor->renderVolume);
        actor->renderVolume = &t3dgnNullDataType;   /* 0x10a47ed0 */
        actor->scaleFactor = 0.0f;
        actor->boundingRadius = 0.0f;
    } else {
        switch (volume->type) {
        case 0x2c:
            copy = t3dDuplicateVolume(world, volume);
            if (!copy)
                result = -49855;
            else {
                t3dDestroyVolume(world, actor->renderVolume);
                actor->renderVolume = copy;
                ((Sphylinder*)copy)->owner = (T3D_OBJECT*)actor;
                actor->boundingRadius = actor->scaleFactor = ((Sphylinder*)copy)->radius;
            }
            break;
        case 0x2a:
            copy = t3dDuplicateVolume(world, volume);
            if (!copy)
                result = -49855;
            else {
                t3dDestroyVolume(world, actor->renderVolume);
                actor->renderVolume = copy;
                ((Sphere*)copy)->owner = (T3D_OBJECT*)actor;
                actor->boundingRadius = actor->scaleFactor = ((Sphere*)copy)->radius;
            }
            break;
        case 0:
            t3dDestroyVolume(world, actor->renderVolume);
            actor->renderVolume = &t3dgnNullDataType;   /* 0x10a47ed0 */
            break;
        default:
            result = -49858;
            break;
        }
    }
    if (!result)
        actor->flags |= 0x20000000;
    return result;
}
