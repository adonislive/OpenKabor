/* 0x1002cb80 _t3dParseBinaryHierarchicalSpriteDef: fragment type 0x10, a hierarchical sprite's definition: its dags (joints)
   and attached skins. Gives the definition from _t3dDefineHierarchicalSprite 0x10017440, 0 when that gives none. */
#include <string.h>
#include "WorldFile.h"
#include "Hsprite.h"

typedef struct BinaryDag {
    int tag;
    unsigned int flags;                 /* 0x04: by its place; not used here, and 0 in all of the game's files */
    int track;                          /* 0x08 */
    int sprite;                         /* 0x0C */
    unsigned int numChildren;           /* 0x10: their numbers follow */
} BinaryDag;

typedef struct BinaryHierarchicalSpriteDef {
    int tag;
    unsigned int flags;                 /* 0x04: 1, 2, 0x200: what is in data; 0x20000: t3dgnDAGCollisionsDataType is its collision volume */
    unsigned int numDags;               /* 0x08 */
    int collisionVolume;                /* 0x0C */
    int data[1];                        /* 0x10: 1: the center, 2: the radius; the dags; 0x200: how many skins, the skins, and for each the dag it
                                           hangs on */
} BinaryHierarchicalSpriteDef;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
void __cdecl _t3dInitDag(T3D_DAG* dag, const char* tag, void* sprite, void* track, unsigned int count, int* children);   /* 0x10018db0 */
HierarchicalSpriteDefinition* __cdecl _t3dDefineHierarchicalSprite(T3D_WORLD* world, const char* tag, unsigned int dagCount, T3D_DAG* dags,
    T3D_XYZ* center, void* volume, float radius, unsigned int skinCount, void** skins, int* links);   /* 0x10017440 */

HierarchicalSpriteDefinition* __cdecl _t3dParseBinaryHierarchicalSpriteDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002cb80 */
{
    BinaryHierarchicalSpriteDef* fragment = (BinaryHierarchicalSpriteDef*)file->fragment;
    int* data = fragment->data;
    unsigned int skinCount = 0;
    void** skins = 0;
    int* skinData = 0;
    void* volume;
    T3D_XYZ center;
    float radius;
    T3D_DAG* dags;
    T3D_DAG* dag;
    T3D_DAG* last;
    HierarchicalSpriteDefinition* definition;
    unsigned int i;

    if (fragment->flags & 0x20000)
        volume = &t3dgnDAGCollisionsDataType;   /* 0x100f931c */
    else if (fragment->collisionVolume)
        volume = getReference(file, fragment->collisionVolume);
    else
        volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
    if (fragment->flags & 1) {
        center = *(T3D_XYZ*)data;
        data += 3;
    } else
        memset(&center, 0, sizeof(center));
    if (fragment->flags & 2)
        radius = *(float*)data++;
    else
        radius = 1.0f;
    dags = (T3D_DAG*)t3dAllocateMemory(fragment->numDags * sizeof(T3D_DAG));
    if (!dags)
        return 0;
    last = dags + fragment->numDags;
    for (dag = dags; dag < last; dag++) {
        BinaryDag* entry = (BinaryDag*)data;
        int* children;
        int* end;
        void* track;
        void* sprite;

        data += sizeof(BinaryDag) / 4;
        children = data;
        end = data + entry->numChildren;
        while (data < end) {
            *data = (int)(dags + *data);
            data++;
        }
        track = getReference(file, entry->track);
        sprite = getReference(file, entry->sprite);
        _t3dInitDag(dag, getFragmentTag(file, entry->tag), sprite, track, entry->numChildren, children);
    }
    if (fragment->flags & 0x200) {
        skinCount = *data++;
        if (skinCount > 0) {
            skins = (void**)t3dAllocateMemory(skinCount * sizeof(*skins));
            for (i = 0; i < skinCount; i++) {
                skins[i] = getReference(file, *data);
                data++;
            }
        }
        skinData = data;
    }
    definition = _t3dDefineHierarchicalSprite(file->world, getFragmentTag(file, fragment->tag), fragment->numDags, dags, &center, volume,
                                          radius, skinCount, skins, skinData);
    if (!definition) {
        t3dDestroyVolume(file->world, volume);
        t3dFreeMemory(dags);
    } else if (file->loadFlags) {
        definition->flags |= 0x10;
        definition->defaultInstance->flags |= 0x10;
    }
    if (skinCount > 0)
        t3dFreeMemory(skins);
    return definition;
}
