/* 0x10018d40 t3dSetHierarchicalSpriteCollisionVolume: gives a hierarchical sprite a copy of a volume as its collision volume and frees
   the old one. Gives 0, or -49855 for a volume of an unknown type, of which no copy is made; then the old one stays. */
#include <windows.h>
#include "Hsprite.h"

int __cdecl t3dSetHierarchicalSpriteCollisionVolume(T3D_WORLD* world, T3D_HIERARCHICALSPRITEINSTANCE* sprite, Volume* volume)   /* 0x10018d40 */
{
    Volume* copy = t3dDuplicateVolume(world, volume);

    if (!copy) {
        OutputDebugString("SetHierarchicalSpriteCollisionVolume: Unable to allocate volume structure\n");
        return -49855;
    }
    t3dDestroyVolume(world, sprite->collisionVolume);
    sprite->collisionVolume = copy;
    return 0;
}
