/* 0x10019580 t3dAddObjectToHSpriteRefSet: puts an object into the list of those that refer to a hierarchical sprite: a particle cloud
   whose place or gravity follows one of its parts (t3dBindParticleCloudSpawn 0x1005aa40, t3dBindParticleCloudGravity 0x1005aac0). Gives
   0, also when it is in the list already, or -49858 when the list can't grow (t3dReallocateMemory 0x10081280 gives 0). Then the list is
   lost while its number stays, and the next look into it crashes: the DLL's own mistake. */
#include "Hsprite.h"

int __cdecl t3dAddObjectToHSpriteRefSet(T3D_HIERARCHICALSPRITEINSTANCE* sprite, void* object)   /* 0x10019580 */
{
    int result = 0;
    unsigned int i;

    for (i = 0; i < sprite->numRefObjects; i++) {
        if (sprite->refObjects[i] == object)
            return 0;
    }
    if (sprite->numRefObjects == sprite->maxRefObjects) {
        unsigned int room;

        if (!sprite->refObjects) {
            room = 5;
            sprite->refObjects = (void**)t3dAllocateMemory(room * sizeof(void*));
        } else {
            room = sprite->maxRefObjects + 5;
            sprite->refObjects = (void**)t3dReallocateMemory(sprite->refObjects, room * sizeof(void*));
        }
        if (!sprite->refObjects) {
            result = -49858;
            goto done;
        }
        sprite->maxRefObjects = room;
    }
    sprite->refObjects[sprite->numRefObjects] = object;
    sprite->numRefObjects++;
done:
    return result;
}
