/* 0x10025720 t3dDestroyWorld: frees a world with all objects in it. Gives 0. */
#include "World.h"

void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
void __cdecl t3dDPVSExit(T3D_WORLD* world);                       /* 0x1007e5c0 */
int __cdecl _t3dDestroyActiveAIList(T3D_WORLD* world);                             /* 0x1000b620 */
int __cdecl _t3dDestroyList(T3D_WORLD* world, int type);             /* 0x1001c220 */
int __cdecl t3dFreeReferenceList(ReferenceList* list);                     /* 0x1001f1f0 */
int __cdecl t3dDestroyDictionary(T3D_WORLD* world);                            /* 0x10012d30 */

int __cdecl t3dDestroyWorld(T3D_WORLD* world)   /* 0x10025720 */
{
    world->flags |= 1;
    t3dDPVSExit(world);
    if (world->nodeStack)
        t3dFreeMemory(world->nodeStack);
    if (world->clipSegmentStack)
        t3dFreeMemory(world->clipSegmentStack);
    if (world->activeAIMemory)
        _t3dDestroyActiveAIList(world);
    if (world->actorInstanceList)
        _t3dDestroyList(world, 0x18);    /* actors */
    if (world->actorDefinitionList)
        _t3dDestroyList(world, 0x17);    /* actor definitions */
    if (world->maxActorInstances > 0) {
        t3dFreeMemory(world->actorInstanceList);
        world->maxActorInstances = 0;
    }
    if (world->compositeSpriteInstanceList)
        _t3dDestroyList(world, 0x12);    /* composite sprites */
    if (world->compositeSpriteDefinitionList)
        _t3dDestroyList(world, 0x11);    /* composite sprite definitions */
    if (world->maxCompositeSpriteInstances > 0) {
        t3dFreeMemory(world->compositeSpriteInstanceList);
        world->maxCompositeSpriteInstances = 0;
    }
    if (world->hierarchicalSpriteInstanceList)
        _t3dDestroyList(world, 0x14);    /* hierarchical sprites */
    if (world->hierarchicalSpriteDefinitionList)
        _t3dDestroyList(world, 0x13);    /* hierarchical sprite definitions */
    if (world->maxHierarchicalSpriteInstances > 0) {
        t3dFreeMemory(world->hierarchicalSpriteInstanceList);
        world->maxHierarchicalSpriteInstances = 0;
    }
    if (world->trackInstanceList)
        _t3dDestroyList(world, 0x16);    /* tracks */
    if (world->trackDefinitionList)
        _t3dDestroyList(world, 0x15);    /* track definitions */
    if (world->maxTrackInstances > 0) {
        t3dFreeMemory(world->trackInstanceList);
        world->maxTrackInstances = 0;
    }
    if (world->sprite3DInstanceList)
        _t3dDestroyList(world, 0x0c);    /* 3D sprites */
    if (world->sprite3DDefinitionList)
        _t3dDestroyList(world, 0x0b);    /* 3D sprite definitions */
    if (world->max3DSpriteInstances > 0) {
        t3dFreeMemory(world->sprite3DInstanceList);
        world->max3DSpriteInstances = 0;
    }
    if (world->sprite2DInstanceList)
        _t3dDestroyList(world, 0x0a);    /* 2D sprites */
    if (world->sprite2DDefinitionList)
        _t3dDestroyList(world, 0x09);    /* 2D sprite definitions */
    if (world->max2DSpriteInstances > 0) {
        t3dFreeMemory(world->sprite2DInstanceList);
        world->max2DSpriteInstances = 0;
    }
    if (world->pointLightList)
        _t3dDestroyList(world, 0x1e);    /* point lights */
    if (world->directionalLightList)
        _t3dDestroyList(world, 0x1f);    /* directional lights */
    if (world->zoneList)
        _t3dDestroyList(world, 0x44);    /* zones */
    t3dFreeReferenceList(&world->zoneReferenceList);
    if (world->regionNumberMemory)
        t3dFreeMemory(world->regionNumberMemory);
    if (world->visibleRegionNumbers)
        t3dFreeMemory(world->visibleRegionNumbers);
    if (world->dmSpriteInstanceList)
        _t3dDestroyList(world, 0x48);    /* DM sprites */
    if (world->dmSpriteDefinitionList)
        _t3dDestroyList(world, 0x47);    /* DM sprite definitions */
    if (world->dmTrackInstanceList)
        _t3dDestroyList(world, 0x4a);    /* DM tracks */
    if (world->dmTrackDefinitionList)
        _t3dDestroyList(world, 0x49);    /* DM track definitions */
    if (world->dmRGBTrackInstanceList)
        _t3dDestroyList(world, 0x4f);    /* DM RGB tracks */
    if (world->dmRGBTrackDefinitionList)
        _t3dDestroyList(world, 0x4e);    /* DM RGB track definitions */
    if (world->fontTextureList)
        _t3dDestroyList(world, 0x50);    /* font textures */
    if (world->stringSpriteList)
        _t3dDestroyList(world, 0x51);    /* string sprites */
    if (world->materialPaletteList)
        _t3dDestroyList(world, 0x46);    /* material palettes */
    if (world->materialList)
        _t3dDestroyList(world, 0x45);    /* materials */
    if (world->particleCloudInstanceList)
        _t3dDestroyList(world, 0x4d);    /* particle clouds */
    if (world->particleCloudDefinitionList)
        _t3dDestroyList(world, 0x4c);    /* particle cloud definitions */
    if (world->blitSpriteInstanceList)
        _t3dDestroyList(world, 0x08);    /* blit sprites */
    if (world->blitSpriteDefinitionList)
        _t3dDestroyList(world, 0x07);    /* blit sprite definitions */
    if (world->maxBlitSpriteInstances > 0) {
        t3dFreeMemory(world->blitSpriteInstanceList);
        world->maxBlitSpriteInstances = 0;
    }
    if (world->regionList)
        _t3dDestroyList(world, 0x19);    /* regions */
    if (world->lightInstanceList)
        _t3dDestroyList(world, 0x1d);    /* lights */
    if (world->simpleSpriteInstanceList)
        _t3dDestroyList(world, 0x06);    /* simple sprites */
    if (world->simpleSpriteDefinitionList)
        _t3dDestroyList(world, 0x05);    /* simple sprite definitions */
    if (world->maxSimpleSpriteInstances > 0) {
        t3dFreeMemory(world->simpleSpriteInstanceList);
        world->maxSimpleSpriteInstances = 0;
    }
    if (world->aiList)
        _t3dDestroyList(world, 0x1a);    /* AIs */
    if (world->bmInfoList)
        _t3dDestroyList(world, 0x1b);    /* bitmaps */
    if (world->lightDefinitionList)
        _t3dDestroyList(world, 0x1c);    /* light definitions */
    if (world->maxLightInstances > 0) {
        t3dFreeMemory(world->lightInstanceList);
        world->maxLightInstances = 0;
    }
    if (world->polyhedronInstanceList)
        _t3dDestroyList(world, 0x02);    /* polyhedrons */
    if (world->polyhedronDefinitionList)
        _t3dDestroyList(world, 0x01);    /* polyhedron definitions */
    if (world->maxPolyhedronInstances > 0) {
        t3dFreeMemory(world->polyhedronInstanceList);
        world->maxPolyhedronInstances = 0;
    }
    if (world->sphereListInstanceList)
        _t3dDestroyList(world, 0x04);    /* sphere lists */
    if (world->sphereListDefinitionList)
        _t3dDestroyList(world, 0x03);    /* sphere list definitions */
    if (world->maxSphereListInstances > 0) {
        t3dFreeMemory(world->sphereListInstanceList);
        world->maxSphereListInstances = 0;
    }
    if (world->type24ObjectList)
        _t3dDestroyList(world, 0x24);    /* nothing makes these (World.h) */
    if (world->paletteList)
        _t3dDestroyList(world, 0x23);    /* palettes */
    if (world->allocationPoolList)
        _t3dDestroyList(world, 0x53);    /* allocation pools */
    if (world->temporaryTagObjects)
        t3dFreeMemory(world->temporaryTagObjects);
    if (world->defaultPaletteFileName)
        t3dFreeMemory(world->defaultPaletteFileName);
    if (world->tag)
        t3dFreeMemory(world->tag);
    t3dDestroyDictionary(world);
    t3dFreeMemory((char*)world->nodes - world->nodesOffset);
    if (world->userData)
        t3dFreeMemory(world->userData);
    if (world->readBuffer) {
        t3dFreeMemory(world->readBuffer);
        world->readBuffer = 0;
    }
    t3dFreeMemory(world);
    return 0;
}
