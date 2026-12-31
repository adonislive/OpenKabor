/* 0x10017440 _t3dDefineHierarchicalSprite: makes a hierarchical sprite definition (type 0x13), with its own copy of the tag, and its
   default instance (type 0x14). `dags` and `volume` are not copied: they become the default instance's and are freed with it; `skins`,
   `links` and each part's subDagList are copied. A part without a sprite (0) gets the object that stands for none. The skins and the parts'
   sprites have one user more. Gives 0, with a message for the debugger, when something other than a hierarchical sprite definition has
   the tag, when a skin is not a DM sprite, or when a part has a sprite of a kind that is not allowed there (allowed: 3D 0x0c,
   hierarchical 0x14, DM 0x48, string 0x51, and the definition of a particle cloud 0x4c); `dags` and `volume` stay the caller's then, but
   in the last case each part already has the copy of its subDagList. When a hierarchical sprite definition has the tag already, a second
   one is made all the same, but only the first is in the dictionary. If making the second fails because of a skin or a sprite, the first
   is taken out of the dictionary: the DLL's own mistake. */
#include <windows.h>
#include "Hsprite.h"

HierarchicalSpriteDefinition* __cdecl _t3dDefineHierarchicalSprite(T3D_WORLD* world, const char* tag, unsigned int dagCount,
    T3D_DAG* dags, const T3D_XYZ* center, Volume* volume, float radius, unsigned int skinCount, T3D_OBJECT** skins,
    int* links)   /* 0x10017440 */
{
    HierarchicalSpriteDefinition* definition;
    HierarchicalSpriteDefinition* result;
    T3D_HIERARCHICALSPRITEINSTANCE* sprite;
    T3D_OBJECT* object;
    T3D_DAG* dag;
    T3D_DAG* last;
    unsigned int i;
    unsigned int j;

    object = (T3D_OBJECT*)t3dGetPointerFromDictionary(world, tag);
    if (object && object->type != 0x13) {
        OutputDebugString("DefineHierarchicalSprite: Tag already exists for another data type\n");
        return 0;
    }
    definition = (HierarchicalSpriteDefinition*)t3dAllocateMemory(sizeof(HierarchicalSpriteDefinition));
    if (!definition) {
        OutputDebugString("DefineHierarchicalSprite: Error allocating memory\n");
        return 0;
    }
    definition->type = 0x13;
    definition->shareCount = 1;
    definition->numDags = dagCount;
    definition->boundingRadius = radius;
    definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
    if (!definition->tag) {
        OutputDebugString("DefineHierarchicalSprite: Allocation of TAG space failed\n");
        t3dFreeMemory(definition);
        return 0;
    }
    strcpy(definition->tag, tag);
    if (_t3dAddItemToList(world, definition)) {
        OutputDebugString("DefineHierarchicalSprite: AddItemToList failed\n");
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return 0;
    }
    if (t3dAddEntryToDictionary(world, definition) < 0) {
        OutputDebugString("DefineHierarchicalSprite: AddEntryToDictionary failed\n");
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return 0;
    }
    sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)t3dAllocateMemory(sizeof(T3D_HIERARCHICALSPRITEINSTANCE));
    if (!sprite) {
        OutputDebugString("DefineHierarchicalSprite: Allocation of DEFAULT INSTANCE failed.\n");
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return 0;
    }
    definition->defaultInstance = sprite;
    sprite->type = 0x14;
    sprite->tag = 0;
    sprite->flags = 0;
    sprite->shareCount = 1;
    sprite->centerOffset = *center;
    sprite->userFrameControl = 0;
    sprite->updateTime = 0;
    sprite->palette = 0;
    sprite->numSkins = 0;
    sprite->maxSkins = 0;
    sprite->skins = 0;
    sprite->definition = definition;
    sprite->skins = (void**)t3dAllocateMemory((skinCount + 5) * sizeof(void*));
    if (!sprite->skins) {
        OutputDebugString("DefineHierarchicalSprite: Allocation of skins for default instance failed\n");
        t3dFreeMemory(sprite);
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return 0;
    }
    sprite->linkUpdatesToDagIndex = (int*)t3dAllocateMemory((skinCount + 5) * sizeof(int));
    if (!sprite->linkUpdatesToDagIndex) {
        OutputDebugString("DefineHierarchicalSprite: Allocation of skins for default instance failed\n");
        t3dFreeMemory(sprite->skins);
        t3dFreeMemory(sprite);
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return 0;
    }
    sprite->numSkins = skinCount;
    sprite->maxSkins = skinCount + 5;
    for (i = 0; i < skinCount; i++) {
        if (skins[i]->type != 0x48) {
            OutputDebugString("DefineHierarchicalSprite: Invalid default skin type\n");
            t3dFreeMemory(sprite->linkUpdatesToDagIndex);
            t3dFreeMemory(sprite->skins);
            t3dFreeMemory(sprite);
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            return 0;
        }
        sprite->skins[i] = skins[i];
    }
    for (i = 0; i < skinCount; i++)
        sprite->linkUpdatesToDagIndex[i] = links[i];
    sprite->collisionVolume = volume;
    sprite->dags = dags;
    sprite->numDags = dagCount;
    if (_t3dAddItemToList(world, sprite)) {
        OutputDebugString("DefineHierarchicalSprite: AddItemToList for default instance failed\n");
        t3dFreeMemory(sprite->linkUpdatesToDagIndex);
        t3dFreeMemory(sprite->skins);
        t3dFreeMemory(sprite);
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return 0;
    }
    for (i = 0; i < dagCount; i++) {
        unsigned int size = dags[i].numSubDags * sizeof(T3D_DAG*);

        if (size) {
            T3D_DAG** list = (T3D_DAG**)t3dAllocateMemory(size);

            if (!list) {
                OutputDebugString("DefineHierarchicalSprite: Alloc of sub dag list for default instance failed\n");
                for (j = 0; j < i; j++)
                    t3dFreeMemory(sprite->dags[j].subDagList);
                _t3dRemoveItemFromList(world, sprite);
                t3dFreeMemory(sprite->linkUpdatesToDagIndex);
                t3dFreeMemory(sprite->skins);
                t3dFreeMemory(sprite);
                t3dRemoveEntryFromDictionary(world, tag);
                _t3dRemoveItemFromList(world, definition);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                return 0;
            }
            for (j = 0; j < dags[i].numSubDags; j++)
                list[j] = &dags[dags[i].subDagList[j] - dags];
            dags[i].subDagList = list;
        } else
            dags[i].subDagList = 0;
    }
    dag = sprite->dags;
    last = dag + definition->numDags;
    for (; dag < last; dag++) {
        if (!dag->sprite)
            dag->sprite = (T3D_OBJECT*)&t3dgnNullDataType;   /* 0x10a47ed0 */
        object = dag->sprite;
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
        default:
            OutputDebugString("DefineHierarchicalSprite: Invalid sprite type\n");
            for (dag--; dag >= sprite->dags; dag--) {
                object = dag->sprite;
                switch (object->type) {
                case 0x0c:
                case 0x14:
                case 0x48:
                case 0x4c:
                case 0x51:
                    t3dUnshareObject(object);
                    break;
                }
            }
            _t3dRemoveItemFromList(world, sprite);
            t3dFreeMemory(sprite->linkUpdatesToDagIndex);
            t3dFreeMemory(sprite->skins);
            t3dFreeMemory(sprite);
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            result = 0;
            goto done;
        }
    }
    for (i = 0; i < sprite->numSkins; i++)
        t3dShareObject(sprite->skins[i]);
    result = definition;
done:
    return result;
}
