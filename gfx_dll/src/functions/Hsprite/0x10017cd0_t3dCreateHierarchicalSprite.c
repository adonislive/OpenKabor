/* 0x10017cd0 t3dCreateHierarchicalSprite: makes a hierarchical sprite of a definition: a copy of its default instance, without a tag,
   with parts and a collision volume of its own. The definition, the skins and the parts' sprites have one user more; only for the
   definition of a particle cloud on a part a new cloud is made, which follows that part. A hierarchical sprite on a part is shared, not
   copied, and its parentDag (_t3dSetBackPointers 0x100182d0) then points into the new sprite, also for the one that had it before.
   `volume` is the one to copy, or 0: the default instance's; or 2: the same, and the clouds are not drawn (flag 0x40); or 3: as 2, and
   the clouds stay when the world's objects are flushed (flag 0x10). With 3, a cloud without a picture would end the program (blitSprite
   is 0 then); all cloud definitions in the game's own files name one. Gives 0 only when `volume` is of a type that t3dDuplicateVolume
   0x10024ef0 does not know; the default instance is then taken out of the world's list in the new sprite's stead: the DLL's own mistake. */
#include <windows.h>
#include "Hsprite.h"
#include "Pcloud.h"

T3D_HIERARCHICALSPRITEINSTANCE* __cdecl t3dCreateHierarchicalSprite(T3D_WORLD* world, HierarchicalSpriteDefinition* definition,
                                                                 Volume* volume)   /* 0x10017cd0 */
{
    T3D_HIERARCHICALSPRITEINSTANCE* sprite;
    T3D_HIERARCHICALSPRITEINSTANCE* result;
    T3D_DAG* dag;
    T3D_DAG* last;
    unsigned int shared = 0;
    int notDrawn = 0;
    int keepOnFlush = 0;
    unsigned int i;
    unsigned int j;
    unsigned int size;
    T3D_XYZ place;

    sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)t3dAllocateMemory(sizeof(T3D_HIERARCHICALSPRITEINSTANCE));
    if (!sprite) {
        OutputDebugString("CreateHierarchicalSprite: Allocation of instance failed\n");
        goto failed;
    }
    *sprite = *definition->defaultInstance;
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
    if ((int)volume == 3) {
        keepOnFlush = 1;
        volume = (Volume*)2;
    }
    if ((int)volume == 2) {
        notDrawn = 1;
        volume = 0;
    }
    if (!volume)
        sprite->collisionVolume = t3dDuplicateVolume(world, definition->defaultInstance->collisionVolume);
    else
        sprite->collisionVolume = t3dDuplicateVolume(world, volume);
    if (!sprite->collisionVolume) {
        OutputDebugString("CreateHierarchicalSpriteInstance: Unable to allocate collision volume\n");
        goto failed;
    }
    sprite->skins = (void**)t3dAllocateMemory(definition->defaultInstance->maxSkins * sizeof(void*));
    if (!sprite->skins) {
        OutputDebugString("CreateHierarchicalSpriteInstance: Unable to allocate attached skin list\n");
        goto failed;
    }
    for (i = 0; i < definition->defaultInstance->numSkins; i++) {
        sprite->skins[i] = definition->defaultInstance->skins[i];
        t3dShareObject(definition->defaultInstance->skins[i]);
        sprite->numSkins++;
    }
    sprite->linkUpdatesToDagIndex = (int*)t3dAllocateMemory(definition->defaultInstance->maxSkins * sizeof(int));
    if (!sprite->linkUpdatesToDagIndex) {
        OutputDebugString("CreateHierarchicalSpriteInstance: Unable to allocate link skin updates list\n");
        goto failed;
    }
    for (i = 0; i < definition->defaultInstance->numSkins; i++)
        sprite->linkUpdatesToDagIndex[i] = definition->defaultInstance->linkUpdatesToDagIndex[i];
    size = definition->numDags * sizeof(T3D_DAG);
    sprite->dags = (T3D_DAG*)t3dAllocateMemory(size);
    if (!sprite->dags) {
        OutputDebugString("CreateHierarchicalSprite: Allocation of Dag list failed.\n");
        goto failed;
    }
    memcpy(sprite->dags, definition->defaultInstance->dags, size);
    for (i = 0; i < definition->numDags; i++, sprite->numDags++) {
        dag = &sprite->dags[i];
        size = dag->numSubDags * sizeof(T3D_DAG*);
        if (size) {
            dag->subDagList = (T3D_DAG**)t3dAllocateMemory(size);
            if (!dag->subDagList) {
                OutputDebugString("CreateHierarchicalSprite: Allocation of subdag list failed\n");
                goto failed;
            }
            for (j = 0; j < dag->numSubDags; j++)
                dag->subDagList[j] = &sprite->dags[definition->defaultInstance->dags[i].subDagList[j] - definition->defaultInstance->dags];
        } else
            dag->subDagList = 0;
    }
    if (_t3dAddItemToList(world, sprite)) {
        OutputDebugString("CreateHierarchicalSprite: AddItemToList failed\n");
        goto failed;
    }
    dag = sprite->dags;
    if (dag->sprite->type == 0x14)
        ((T3D_HIERARCHICALSPRITEINSTANCE*)dag->sprite)->parentDag = 0;
    dag->parent = 0;
    dag->hierarchicalSprite = sprite;
    for (i = 0; i < dag->numSubDags; i++)
        _t3dSetBackPointers(sprite, dag->subDagList[i], dag);
    dag = sprite->dags;
    last = dag + definition->numDags;
    for (; dag < last; dag++, shared++) {
        switch (dag->sprite->type) {
        case 0x00:
            break;
        case 0x0c:
        case 0x14:
        case 0x48:
        case 0x51:
            t3dShareObject(dag->sprite);
            break;
        case 0x4c: {
            T3D_PARTICLECLOUDINSTANCE* cloud;

            place.x = 0.0f;
            place.y = 0.0f;
            place.z = 0.0f;
            cloud = t3dCreateParticleCloud(world, (PCloudDef*)dag->sprite, &place, 0, 0);
            dag->sprite = (T3D_OBJECT*)cloud;
            if (!cloud)
                goto failed;
            if (notDrawn)
                cloud->flags |= 0x40;
            if (keepOnFlush) {
                cloud->flags |= 0x10;
                cloud->blitSprite->flags |= 0x10;
            }
            t3dBindParticleCloudSpawn((T3D_PARTICLECLOUDINSTANCE*)dag->sprite, (T3D_OBJECT*)dag);
            break;
        }
        default:
            DebugBreak();
        }
    }
    definition->shareCount++;
    result = sprite;
    goto done;

failed:
    if (sprite) {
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
    }
    result = 0;
done:
    return result;
}
