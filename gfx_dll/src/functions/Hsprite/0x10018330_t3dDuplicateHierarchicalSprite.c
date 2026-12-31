/* 0x10018330 t3dDuplicateHierarchicalSprite: makes a copy of a hierarchical sprite, without its tag, with parts and a collision volume
   of its own; the parts are where those of the original are. The definition, the skins and the parts' sprites have one user more; only
   for a particle cloud on a part a new one is made of the same definition, which follows that part. A hierarchical sprite on a part is
   shared, not copied, and its parentDag (_t3dSetBackPointers 0x100182d0) then points into the new sprite, also for the one that had it
   before. `volume` is the one to copy, or 0: the sprite's; the 2 and 3 of t3dCreateHierarchicalSprite 0x10017cd0 are not known here.
   Gives 0 only when `volume` is of a type that t3dDuplicateVolume 0x10024ef0 does not know; the original is then taken out of the world's
   list in the copy's stead: the DLL's own mistake. A definition's default instance with a particle cloud should not be copied this way:
   the copy gets the cloud's definition itself, for which t3dDestroyHierarchicalSprite 0x100188c0 calls DebugBreak. */
#include <windows.h>
#include "Hsprite.h"
#include "Pcloud.h"

T3D_HIERARCHICALSPRITEINSTANCE* __cdecl t3dDuplicateHierarchicalSprite(T3D_WORLD* world, T3D_HIERARCHICALSPRITEINSTANCE* from,
                                                                    Volume* volume)   /* 0x10018330 */
{
    T3D_HIERARCHICALSPRITEINSTANCE* sprite;
    T3D_DAG* dag;
    T3D_DAG* last;
    unsigned int shared = 0;
    unsigned int i;
    unsigned int j;
    unsigned int bytes;
    T3D_XYZ place;

    sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)t3dAllocateMemory(sizeof(T3D_HIERARCHICALSPRITEINSTANCE));
    if (!sprite) {
        OutputDebugString("DuplicateHierarchicalSprite: Allocation of instance failed\n");
        return 0;
    }
    *sprite = *from;
    sprite->tag = 0;
    sprite->flags = 0;
    sprite->shareCount = 0;
    sprite->collisionVolume = 0;
    sprite->numSkins = 0;
    sprite->skins = 0;
    sprite->linkUpdatesToDagIndex = 0;
    sprite->numDags = 0;
    sprite->dags = 0;
    sprite->numRefObjects = 0;
    sprite->maxRefObjects = 0;
    sprite->refObjects = 0;
    if (!volume)
        sprite->collisionVolume = t3dDuplicateVolume(world, from->collisionVolume);
    else
        sprite->collisionVolume = t3dDuplicateVolume(world, volume);
    if (!sprite->collisionVolume) {
        OutputDebugString("DuplicateSprite: Unable to allocate collision volume\n");
        goto failed;
    }
    sprite->skins = (void**)t3dAllocateMemory(from->maxSkins * sizeof(void*));
    if (!sprite->skins) {
        OutputDebugString("CreateHierarchicalSpriteInstance: Unable to allocate attached skin list\n");
        goto failed;
    }
    for (i = 0; i < from->numSkins; i++) {
        sprite->skins[i] = from->skins[i];
        t3dShareObject(from->skins[i]);
        sprite->numSkins++;
    }
    sprite->linkUpdatesToDagIndex = (int*)t3dAllocateMemory(from->maxSkins * sizeof(int));
    if (!sprite->linkUpdatesToDagIndex) {
        OutputDebugString("CreateHierarchicalSpriteInstance: Unable to allocate attached skin list\n");
        goto failed;
    }
    for (i = 0; i < from->numSkins; i++)
        sprite->linkUpdatesToDagIndex[i] = from->linkUpdatesToDagIndex[i];
    bytes = from->numDags * sizeof(T3D_DAG);
    sprite->dags = (T3D_DAG*)t3dAllocateMemory(bytes);
    if (!sprite->dags) {
        OutputDebugString("CreateHierarchicalSprite: Allocation of Dag list failed.\n");
        goto failed;
    }
    memcpy(sprite->dags, from->dags, bytes);
    if (_t3dAddItemToList(world, sprite)) {
        OutputDebugString("CreateHierarchicalSprite: AddItemToList failed\n");
        goto failed;
    }
    for (i = 0; i < from->numDags; i++, sprite->numDags++) {
        unsigned int size = sprite->dags[i].numSubDags * sizeof(T3D_DAG*);

        if (size) {
            sprite->dags[i].subDagList = (T3D_DAG**)t3dAllocateMemory(size);
            if (!sprite->dags[i].subDagList) {
                OutputDebugString("DuplicateHierarchicalSprite: AddItemToList for default instance failed\n");
                goto failed;
            }
            for (j = 0; j < sprite->dags[i].numSubDags; j++)
                sprite->dags[i].subDagList[j] = &sprite->dags[from->dags[i].subDagList[j] - from->dags];
        } else
            sprite->dags[i].subDagList = 0;
    }
    dag = sprite->dags;
    if (dag->sprite->type == 0x14)
        ((T3D_HIERARCHICALSPRITEINSTANCE*)dag->sprite)->parentDag = 0;
    dag->parent = 0;
    dag->hierarchicalSprite = sprite;
    for (i = 0; i < dag->numSubDags; i++)
        _t3dSetBackPointers(sprite, dag->subDagList[i], dag);
    dag = sprite->dags;
    last = dag + from->numDags;
    for (; dag < last; dag++, shared++) {
        T3D_OBJECT* object = dag->sprite;

        switch (object->type) {
        case 0x00:
            break;
        case 0x0c:
        case 0x14:
        case 0x48:
        case 0x4c:
        case 0x51:
            t3dShareObject(object);
            break;
        case 0x4d: {
            T3D_PARTICLECLOUDINSTANCE* cloud;

            place.x = 0.0f;
            place.y = 0.0f;
            place.z = 0.0f;
            cloud = t3dCreateParticleCloud(world, ((T3D_PARTICLECLOUDINSTANCE*)object)->definition, &place, 0, 0);
            dag->sprite = (T3D_OBJECT*)cloud;
            if (!cloud)
                goto failed;
            t3dBindParticleCloudSpawn(cloud, (T3D_OBJECT*)dag);
            break;
        }
        default:
            DebugBreak();
        }
    }
    sprite->definition->shareCount++;
    return sprite;

failed:
    dag = sprite->dags;
    if (dag && shared > 0) {
        for (i = 0; i < shared; i++, dag++) {
            T3D_OBJECT* object = dag->sprite;

            switch (object->type) {
            case 0x00:
                break;
            case 0x0c:
            case 0x14:
            case 0x48:
            case 0x51:
                t3dUnshareObject(object);
                break;
            case 0x4d:
                t3dDestroyParticleCloud(world, (struct T3D_PARTICLECLOUDINSTANCE**)&dag->sprite);
                break;
            default:
                DebugBreak();
            }
        }
    }
    if (sprite->skins) {
        for (i = 0; i < sprite->numSkins; i++)
            t3dUnshareObject(sprite->skins[i]);
        t3dFreeMemory(sprite->skins);
    }
    if (sprite->linkUpdatesToDagIndex)
        t3dFreeMemory(sprite->linkUpdatesToDagIndex);
    if (sprite->dags) {
        for (i = 0; i < sprite->numDags; i++) {
            if (sprite->dags[i].subDagList)
                t3dFreeMemory(sprite->dags[i].subDagList);
        }
        t3dFreeMemory(sprite->dags);
    }
    if (sprite->collisionVolume)
        t3dDestroyVolume(world, sprite->collisionVolume);
    if (sprite->refObjects)
        t3dFreeMemory(sprite->refObjects);
    if (sprite->number != -1)
        _t3dRemoveItemFromList(world, sprite);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    t3dFreeMemory(sprite);
    return 0;
}
