/* 0x10017a90 t3dUndefineHierarchicalSprite: frees a definition and its default instance, with its parts and its collision volume, when
   nothing else uses them. The skins and the parts' sprites have one user less, and are freed when that was the last; the definition of a
   particle cloud is not freed. Gives 0, or -49852 while one of the two is still used. */
#include <windows.h>
#include "Hsprite.h"

int __cdecl t3dUndefineHierarchicalSprite(T3D_WORLD* world, HierarchicalSpriteDefinition* definition)   /* 0x10017a90 */
{
    T3D_HIERARCHICALSPRITEINSTANCE* sprite = definition->defaultInstance;
    T3D_DAG* dag;
    T3D_DAG* last;
    unsigned int i;
    int result;

    if (definition->shareCount != 1 || sprite->shareCount != 1)
        return -49852;
    t3dDestroyVolume(world, sprite->collisionVolume);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    _t3dRemoveItemFromList(world, sprite);
    for (i = 0; i < sprite->numSkins; i++) {
        t3dUnshareObject(sprite->skins[i]);
        s3dDestroyDMSprite(world, sprite->skins[i]);
    }
    t3dFreeMemory(sprite->skins);
    t3dFreeMemory(sprite->linkUpdatesToDagIndex);
    dag = sprite->dags;
    last = dag + definition->numDags;
    for (; dag < last; dag++) {
        switch (dag->sprite->type) {
        case 0x00:
            break;
        case 0x0c:
            t3dUnshareObject(dag->sprite);
            t3dDestroy3DSprite(world, dag->sprite);
            break;
        case 0x48:
            t3dUnshareObject(dag->sprite);
            s3dDestroyDMSprite(world, dag->sprite);
            break;
        case 0x4c:
            t3dUnshareObject(dag->sprite);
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
        if (dag->tag)
            t3dFreeMemory(dag->tag);
        t3dFreeMemory(dag->subDagList);
    }
    t3dFreeMemory(sprite->dags);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return result;
}
