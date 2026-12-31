/* 0x100188c0 t3dDestroyHierarchicalSprite: frees a hierarchical sprite when nothing uses it, with its parts and its collision volume.
   Its definition has one user less, and so have the skins and the parts' sprites, which are freed when that was the last. The particle
   clouds that follow one of its parts are freed too; they take themselves out of the list of objects that refer to it. Gives 0, or
   -49851 while the sprite is still used. If something else still uses one of those clouds, it stays, and so do the clouds after it in
   the list, although the parts that they follow are freed: the DLL's own mistake. */
#include <windows.h>
#include "Hsprite.h"

int __cdecl t3dDestroyHierarchicalSprite(T3D_WORLD* world, T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x100188c0 */
{
    T3D_DAG* dag;
    T3D_DAG* last;
    T3D_OBJECT** object;
    unsigned int i;
    int result;

    if (sprite->shareCount)
        return -49851;
    sprite->definition->shareCount--;
    t3dDestroyVolume(world, sprite->collisionVolume);
    for (i = 0; i < sprite->numSkins; i++) {
        t3dUnshareObject(sprite->skins[i]);
        s3dDestroyDMSprite(world, sprite->skins[i]);
    }
    t3dFreeMemory(sprite->skins);
    t3dFreeMemory(sprite->linkUpdatesToDagIndex);
    last = sprite->dags + sprite->definition->numDags;
    for (dag = sprite->dags; dag < last; dag++) {
        switch (dag->sprite->type) {
        case 0x00:
        case 0x4d:
            break;
        case 0x0c:
            t3dUnshareObject(dag->sprite);
            t3dDestroy3DSprite(world, dag->sprite);
            break;
        case 0x48:
            t3dUnshareObject(dag->sprite);
            s3dDestroyDMSprite(world, dag->sprite);
            break;
        case 0x51:
            t3dUnshareObject(dag->sprite);
            s3dDestroyStringSprite(world, dag->sprite);
            break;
        case 0x14:
            t3dUnshareObject(dag->sprite);
            t3dDestroyHierarchicalSprite(world, (T3D_HIERARCHICALSPRITEINSTANCE*)dag->sprite);
            break;
        default:
            DebugBreak();
        }
        t3dFreeMemory(dag->subDagList);
    }
    i = sprite->numRefObjects;
    object = (T3D_OBJECT**)sprite->refObjects;
    for (; i; i--) {
        if (*object) {
            if ((*object)->type != 0x4d)
                object++;
            else
                t3dDestroyParticleCloud(world, (struct T3D_PARTICLECLOUDINSTANCE**)object);
        }
    }
    if (sprite->refObjects)
        t3dFreeMemory(sprite->refObjects);
    t3dFreeMemory(sprite->dags);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    result = _t3dRemoveItemFromList(world, sprite);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    return result;
}
