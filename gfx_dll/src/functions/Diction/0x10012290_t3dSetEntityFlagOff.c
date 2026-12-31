/* 0x10012290 t3dSetEntityFlagOff: clears flags of the object an entry stands for. Always gives 0. Named as in the Mac and PPC clients,
   clearResourceFlags here before. */
#include "Diction.h"

#define CLEAR_FLAGS(list) \
    ((T3D_OBJECT*)world->list[entry->typeAndNumber & 0xffffff])->flags &= ~flags; break;

int __cdecl t3dSetEntityFlagOff(T3D_WORLD* world, T3D_DICTENTRY* entry, unsigned int flags)   /* 0x10012290 */
{
    switch (entry->typeAndNumber >> 24) {
    case 0x03: CLEAR_FLAGS(sphereListDefinitionList)
    case 0x04: CLEAR_FLAGS(sphereListInstanceList)
    case 0x01: CLEAR_FLAGS(polyhedronDefinitionList)
    case 0x02: CLEAR_FLAGS(polyhedronInstanceList)
    case 0x05: CLEAR_FLAGS(simpleSpriteDefinitionList)
    case 0x06: CLEAR_FLAGS(simpleSpriteInstanceList)
    case 0x07: CLEAR_FLAGS(blitSpriteDefinitionList)
    case 0x08: CLEAR_FLAGS(blitSpriteInstanceList)
    case 0x09: CLEAR_FLAGS(sprite2DDefinitionList)
    case 0x0a: CLEAR_FLAGS(sprite2DInstanceList)
    case 0x0b: CLEAR_FLAGS(sprite3DDefinitionList)
    case 0x0c: CLEAR_FLAGS(sprite3DInstanceList)
    case 0x11: CLEAR_FLAGS(compositeSpriteDefinitionList)
    case 0x12: CLEAR_FLAGS(compositeSpriteInstanceList)
    case 0x13: CLEAR_FLAGS(hierarchicalSpriteDefinitionList)
    case 0x14: CLEAR_FLAGS(hierarchicalSpriteInstanceList)
    case 0x15: CLEAR_FLAGS(trackDefinitionList)
    case 0x16: CLEAR_FLAGS(trackInstanceList)
    case 0x17: CLEAR_FLAGS(actorDefinitionList)
    case 0x18: CLEAR_FLAGS(actorInstanceList)
    case 0x4c: CLEAR_FLAGS(particleCloudDefinitionList)
    case 0x4d: CLEAR_FLAGS(particleCloudInstanceList)
    case 0x19: CLEAR_FLAGS(regionList)
    case 0x1a: CLEAR_FLAGS(aiList)
    case 0x1b: CLEAR_FLAGS(bmInfoList)
    case 0x1c: CLEAR_FLAGS(lightDefinitionList)
    case 0x1d: CLEAR_FLAGS(lightInstanceList)
    case 0x1e: CLEAR_FLAGS(pointLightList)
    case 0x1f: CLEAR_FLAGS(directionalLightList)
    case 0x23: CLEAR_FLAGS(paletteList)
    case 0x24: CLEAR_FLAGS(type24ObjectList)
    case 0x44: CLEAR_FLAGS(zoneList)
    case 0x45: CLEAR_FLAGS(materialList)
    case 0x46: CLEAR_FLAGS(materialPaletteList)
    case 0x47: CLEAR_FLAGS(dmSpriteDefinitionList)
    case 0x48: CLEAR_FLAGS(dmSpriteInstanceList)
    case 0x49: CLEAR_FLAGS(dmTrackDefinitionList)
    case 0x4a: CLEAR_FLAGS(dmTrackInstanceList)
    case 0x4e: CLEAR_FLAGS(dmRGBTrackDefinitionList)
    case 0x4f: CLEAR_FLAGS(dmRGBTrackInstanceList)
    case 0x50: CLEAR_FLAGS(fontTextureList)
    case 0x51: CLEAR_FLAGS(stringSpriteList)
    case 0x53: CLEAR_FLAGS(allocationPoolList)
    }
    return 0;
}
