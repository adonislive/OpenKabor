/* 0x100239d0 t3dFlushWorld: empties the world: destroys its objects, but not those with flag 0x10 and what is still used (_t3dFlushList
   0x10022da0), and frees its BSP nodes and lists of region numbers and all detail palettes. The world itself stays. Gives 0, whatever became of the objects. */
#include "T3dflush.h"

int __cdecl t3dClearReferenceList(ReferenceList* list);                        /* 0x1001f040 */
void __cdecl _t3dCleanUpDetailPaletteInfo(T3D_WORLD* world);                            /* 0x1000e870 */

int __cdecl t3dFlushWorld(T3D_WORLD* world)   /* 0x100239d0 */
{
    _t3dCleanUpDetailPaletteInfo(world);
    if (world->actorInstanceList)
        _t3dFlushList(world, 0x18);           /* actors */
    if (world->actorDefinitionList)
        _t3dFlushList(world, 0x17);           /* actor definitions */
    if (world->compositeSpriteInstanceList)
        _t3dFlushList(world, 0x12);           /* composite sprites */
    if (world->compositeSpriteDefinitionList)
        _t3dFlushList(world, 0x11);           /* composite sprite definitions */
    if (world->hierarchicalSpriteInstanceList)
        _t3dFlushList(world, 0x14);           /* hierarchical sprites */
    if (world->hierarchicalSpriteDefinitionList)
        _t3dFlushList(world, 0x13);           /* hierarchical sprite definitions */
    if (world->trackInstanceList)
        _t3dFlushList(world, 0x16);           /* tracks */
    if (world->trackDefinitionList)
        _t3dFlushList(world, 0x15);           /* track definitions */
    if (world->sprite3DInstanceList)
        _t3dFlushList(world, 0x0c);           /* 3D sprites */
    if (world->sprite3DDefinitionList)
        _t3dFlushList(world, 0x0b);           /* 3D sprite definitions */
    if (world->sprite2DInstanceList)
        _t3dFlushList(world, 0x0a);           /* 2D sprites */
    if (world->sprite2DDefinitionList)
        _t3dFlushList(world, 0x09);           /* 2D sprite definitions */
    if (world->pointLightList)
        _t3dFlushList(world, 0x1e);           /* point lights */
    if (world->directionalLightList)
        _t3dFlushList(world, 0x1f);           /* directional lights */
    if (world->zoneList)
        _t3dFlushList(world, 0x44);           /* zones */
    t3dClearReferenceList(&world->zoneReferenceList);
    if (world->regionNumberMemory) {
        t3dFreeMemory(world->regionNumberMemory);
        world->regionNumberMemory = 0;
    }
    if (world->dmSpriteInstanceList)
        _t3dFlushList(world, 0x48);           /* DM sprites */
    if (world->dmSpriteDefinitionList)
        _t3dFlushList(world, 0x47);           /* DM sprite definitions */
    if (world->dmTrackInstanceList)
        _t3dFlushList(world, 0x4a);           /* DM tracks */
    if (world->dmTrackDefinitionList)
        _t3dFlushList(world, 0x49);           /* DM track definitions */
    if (world->dmRGBTrackInstanceList)
        _t3dFlushList(world, 0x4f);           /* DM RGB tracks */
    if (world->dmRGBTrackDefinitionList)
        _t3dFlushList(world, 0x4e);           /* DM RGB track definitions */
    if (world->fontTextureList)
        _t3dFlushList(world, 0x50);           /* font textures */
    if (world->stringSpriteList)
        _t3dFlushList(world, 0x51);           /* string sprites */
    if (world->materialPaletteList)
        _t3dFlushList(world, 0x46);           /* material palettes */
    if (world->materialList)
        _t3dFlushList(world, 0x45);           /* materials */
    if (world->particleCloudInstanceList)
        _t3dFlushList(world, 0x4d);           /* particle clouds */
    if (world->particleCloudDefinitionList)
        _t3dFlushList(world, 0x4c);           /* particle cloud definitions */
    if (world->blitSpriteInstanceList)
        _t3dFlushList(world, 0x08);           /* blit sprites */
    if (world->blitSpriteDefinitionList)
        _t3dFlushList(world, 0x07);           /* blit sprite definitions */
    if (world->regionList)
        _t3dFlushList(world, 0x19);           /* regions */
    if (world->lightInstanceList)
        _t3dFlushList(world, 0x1d);           /* lights */
    if (world->simpleSpriteInstanceList)
        _t3dFlushList(world, 0x06);           /* simple sprites */
    if (world->simpleSpriteDefinitionList)
        _t3dFlushList(world, 0x05);           /* simple sprite definitions */
    if (world->aiList)
        _t3dFlushList(world, 0x1a);           /* AIs */
    if (world->bmInfoList)
        _t3dFlushList(world, 0x1b);           /* bitmaps */
    if (world->lightDefinitionList)
        _t3dFlushList(world, 0x1c);           /* light definitions */
    if (world->polyhedronInstanceList)
        _t3dFlushList(world, 0x02);           /* polyhedrons */
    if (world->polyhedronDefinitionList)
        _t3dFlushList(world, 0x01);           /* polyhedron definitions */
    if (world->sphereListInstanceList)
        _t3dFlushList(world, 0x04);           /* sphere lists */
    if (world->sphereListDefinitionList)
        _t3dFlushList(world, 0x03);           /* sphere list definitions */
    if (world->paletteList)
        _t3dFlushList(world, 0x23);           /* palettes */
    if (world->allocationPoolList)
        _t3dFlushList(world, 0x53);           /* allocation pools */
    t3dFreeMemory((char*)world->nodes - world->nodesOffset);
    world->nodes = 0;
    world->nodesOffset = 0;
    if (world->visibleRegionNumbers) {
        t3dFreeMemory(world->visibleRegionNumbers);
        world->visibleRegionNumbers = 0;
    }
    return 0;
}
