/* 0x1002ea60 _t3dParseBinaryRegion: fragment types 0x22 and 0x23, a region, the next of the world file's regions. dynamicInfo gets type
   0x27; for 0x23 the caller, _t3dReadBinaryWorldObject 0x1002b4e0, makes it 0x29 afterwards. In a text world file these are REGION
   and ACTIVEGEOMETRYREGION; no code of the DLL treats the two differently. The region's flag 0x20 says that its renderInfo, dynamicInfo,
   collisionInfo, tag and visible regions lie in one piece of memory. A fragment without a sphere (flag 1) has its center read through a
   NULL pointer: the DLL's own mistake. Gives the region, 0 when the file has more of them than its header says
   (file->numRegions). One whose tag is in the dictionary already is made all the same, but stays out of the dictionary. */
#include <string.h>
#include "WorldFile.h"
#include "Zoneapi.h"

typedef struct BinaryRegion {
    int tag;
    unsigned int flags;                 /* 0x04: 1: it has a sphere, 2, 4: a number each that is skipped (in a text file REVERBVOLUME and
                                           REVERBOFFSET), 0x20, 0x80: the visible regions' listFormat is 1, 2 (Zoneapi.h), 0x40, 0x100: its
                                           sprite */
    int ambientLight;                   /* 0x08 */
    unsigned int otherCounts[6];        /* 0x0C: not used here: the lists they count would come first in data, and nothing skips them; 0 in all of
                                           the game's files. By the words of a text file: region vertices, proximal regions, render
                                           vertices, walls, obstacles, cutting obstacles; the order is our reading */
    unsigned int numVisNodes;           /* 0x24: how many nodes of 28 bytes come first in data; they are skipped */
    unsigned int numVisLists;           /* 0x28: not used here: only the first list is read; 1 in all of the game's files */
    char data[1];                       /* 0x2C: the nodes, the list of visible regions with its length before it, 1: the sphere, 2, 4: the two
                                           numbers, the size of the user data and the user data (skipped), the sprite */
} BinaryRegion;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
void* __cdecl s3dAllocateMemoryFromPool(T3D_WORLD* world, unsigned int size, int kind);   /* 0x1001fcf0 */
int __cdecl t3dInitReferenceList(void* list, unsigned int count);   /* 0x1001eff0 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);   /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);   /* 0x1001bc40 */

/* fills a region and puts it into the world's list; 0, or -49858 for one with a tag in a world without a dictionary. The name is the PPC
   client's, whose function can also get the memory itself */
static __inline int _t3dCreateRegion(T3D_WORLD* world, T3D_REGION* region, char* memory, const char* tag, T3D_OBJECT* light, int listFormat,
    unsigned int count, const void* visible, T3D_XYZ* center, float radius, void* sprite)
{
    RegionRenderInfo* renderInfo;
    T3D_REGIONDYNAMICINFO* dynamicInfo;
    T3D_REGIONCOLLISIONINFO* collisionInfo;
    unsigned int size;

    memset(region, 0, sizeof(*region));
    region->type = 0x19;
    renderInfo = (RegionRenderInfo*)memory;
    memory += sizeof(*renderInfo);
    dynamicInfo = (T3D_REGIONDYNAMICINFO*)memory;
    memory += sizeof(*dynamicInfo);
    collisionInfo = (T3D_REGIONCOLLISIONINFO*)memory;
    memory += sizeof(*collisionInfo);
    region->flags |= 0x20;
    if (tag) {
        region->tag = memory;
        memory += strlen(tag) + 1;
        strcpy(region->tag, tag);
    } else
        region->tag = 0;
    memset(renderInfo, 0, sizeof(*renderInfo));
    renderInfo->type = 0x25;
    region->renderInfo = renderInfo;
    memset(dynamicInfo, 0, sizeof(*dynamicInfo));
    dynamicInfo->type = 0x27;
    region->dynamicInfo = dynamicInfo;
    memset(collisionInfo, 0, sizeof(*collisionInfo));
    collisionInfo->type = 0x26;
    region->collisionInfo = collisionInfo;
    renderInfo->ambientLight = 0;
    if (light) {
        renderInfo->ambientLight = (void*)light;
        light->shareCount++;
    }
    renderInfo->visibleLists = (VisibleList*)memory;
    renderInfo->listFormat = listFormat;
    renderInfo->visibleLists->length = count;
    memory += sizeof(VisibleList);
    renderInfo->visibleLists->regions = memory;
    if (listFormat != 2)
        memcpy(renderInfo->visibleLists->regions, visible, count * 2);
    else
        memcpy(renderInfo->visibleLists->regions, visible, count);
    region->boundingSphere.type = 0x2b;
    region->boundingSphere.center = *center;
    region->boundingSphere.radius = radius;
    if (sprite)
        renderInfo->sprite = sprite;
    dynamicInfo->reverbVolume = 0.0f;
    dynamicInfo->reverbOffset = 0;
    dynamicInfo->actorNumbers = t3dAllocateMemory(0x40);
    if (!dynamicInfo->actorNumbers)
        goto failed;
    dynamicInfo->maxActors = 0x10;
    dynamicInfo->lights = t3dAllocateMemory(0x0C);
    if (!dynamicInfo->lights)
        goto failed;
    dynamicInfo->maxLights = 3;
    dynamicInfo->field_24 = 0;
    dynamicInfo->field_20 = 3;
    if (t3dInitReferenceList(&dynamicInfo->zones, 3))
        goto failed;
    if (_t3dAddItemToList(world, region))
        goto failed;
    if (tag) {
        if (t3dAddEntryToDictionary(world, region) < 0) {
            _t3dRemoveItemFromList(world, region);
            goto failed;
        }
    }
    return 0;
failed:
    if (region) {
        if (dynamicInfo) {
            if (dynamicInfo->lights)
                t3dFreeMemory(dynamicInfo->lights);
            if (dynamicInfo->actorNumbers)
                t3dFreeMemory(dynamicInfo->actorNumbers);
        }
        if (renderInfo->ambientLight)
            ((T3D_OBJECT*)renderInfo->ambientLight)->shareCount--;
    }
    return -49858;
}

T3D_REGION* __cdecl _t3dParseBinaryRegion(T3D_BINARYLOADCONTEXT* file)   /* 0x1002ea60 */
{
    BinaryRegion* fragment = (BinaryRegion*)file->fragment;
    void* sprite = 0;
    const char* tag = 0;
    T3D_OBJECT* light = 0;
    int listFormat = 0;
    T3D_REGION* region;
    char* data;
    const void* visible;
    T3D_XYZ* center;
    float radius;
    unsigned int count, size;
    char* memory;

    if (file->numRegionsMade >= file->numRegions)
        goto none;
    region = file->regions + file->numRegionsMade;
    if (fragment->tag)
        tag = getFragmentTag(file, fragment->tag);
    if (fragment->ambientLight)
        light = (T3D_OBJECT*)getReference(file, fragment->ambientLight);
    data = fragment->data;
    if (fragment->numVisNodes > 0)
        data += fragment->numVisNodes * 28;
    if (fragment->flags & 0x20)
        listFormat = 1;
    else if (fragment->flags & 0x80)
        listFormat = 2;
    count = *(unsigned short*)data;
    data += 2;
    visible = data;
    if (listFormat != 2)
        data += count * 2;
    else
        data += count;
    if (fragment->flags & 1) {
        center = (T3D_XYZ*)data;
        data += 12;
        radius = *(float*)data;
        data += 4;
    } else
        center = 0;
    if (fragment->flags & 2)
        data += 4;
    if (fragment->flags & 4)
        data += 4;
    size = *(unsigned int*)data;
    data += 4;
    if (size > 0)
        data += size;
    if (fragment->flags & 0x40) {
        sprite = getReference(file, *(int*)data);
        data += 4;
    }
    if (fragment->flags & 0x100)
        sprite = getReference(file, *(int*)data);
    size = sizeof(RegionRenderInfo) + sizeof(T3D_REGIONDYNAMICINFO) + sizeof(T3D_REGIONCOLLISIONINFO);
    if (listFormat == 0)
        size += count * 2;
    else if (listFormat == 1)
        size += count * 2;
    else if (listFormat == 2)
        size += count;
    size += sizeof(VisibleList);
    if (tag)
        size += strlen(tag) + 1;
    memory = (char*)s3dAllocateMemoryFromPool(file->world, size, file->loadFlags);
    if (memory) {
        if (_t3dCreateRegion(file->world, region, memory, tag, light, listFormat, count, visible, center, radius, sprite))
            goto none;
        if (file->loadFlags)
            region->flags |= 0x10;
        file->numRegionsMade++;
    }
    return region;
none:
    return 0;
}
