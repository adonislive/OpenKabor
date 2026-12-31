/* 0x10012980 t3dGetPointerFromDictionary: the object a tag stands for; 0 if there is none or the world has no dictionary. */
#include "Diction.h"

#define GET_OBJECT(list) \
    result = world->list[index]; break;

void* __cdecl t3dGetPointerFromDictionary(T3D_WORLD* world, const char* tag)   /* 0x10012980 */
{
    T3D_DICTENTRY* entry;
    void* result = 0;
    unsigned int index;

    if (world->dictionary && (entry = _t3dGetDictionaryEntry((T3D_DICTIONARY*)world->dictionary, tag)) != 0) {
        index = entry->typeAndNumber & 0xffffff;
        switch (entry->typeAndNumber >> 24) {
        case 0x03: GET_OBJECT(sphereListDefinitionList)
        case 0x04: GET_OBJECT(sphereListInstanceList)
        case 0x01: GET_OBJECT(polyhedronDefinitionList)
        case 0x02: GET_OBJECT(polyhedronInstanceList)
        case 0x05: GET_OBJECT(simpleSpriteDefinitionList)
        case 0x06: GET_OBJECT(simpleSpriteInstanceList)
        case 0x07: GET_OBJECT(blitSpriteDefinitionList)
        case 0x08: GET_OBJECT(blitSpriteInstanceList)
        case 0x09: GET_OBJECT(sprite2DDefinitionList)
        case 0x0a: GET_OBJECT(sprite2DInstanceList)
        case 0x0b: GET_OBJECT(sprite3DDefinitionList)
        case 0x0c: GET_OBJECT(sprite3DInstanceList)
        case 0x11: GET_OBJECT(compositeSpriteDefinitionList)
        case 0x12: GET_OBJECT(compositeSpriteInstanceList)
        case 0x13: GET_OBJECT(hierarchicalSpriteDefinitionList)
        case 0x14: GET_OBJECT(hierarchicalSpriteInstanceList)
        case 0x15: GET_OBJECT(trackDefinitionList)
        case 0x16: GET_OBJECT(trackInstanceList)
        case 0x17: GET_OBJECT(actorDefinitionList)
        case 0x18: GET_OBJECT(actorInstanceList)
        case 0x4c: GET_OBJECT(particleCloudDefinitionList)
        case 0x4d: GET_OBJECT(particleCloudInstanceList)
        case 0x19: GET_OBJECT(regionList)
        case 0x1a: GET_OBJECT(aiList)
        case 0x1b: GET_OBJECT(bmInfoList)
        case 0x1c: GET_OBJECT(lightDefinitionList)
        case 0x1d: GET_OBJECT(lightInstanceList)
        case 0x1e: GET_OBJECT(pointLightList)
        case 0x1f: GET_OBJECT(directionalLightList)
        case 0x23: GET_OBJECT(paletteList)
        case 0x24: GET_OBJECT(type24ObjectList)
        case 0x44: GET_OBJECT(zoneList)
        case 0x45: GET_OBJECT(materialList)
        case 0x46: GET_OBJECT(materialPaletteList)
        case 0x47: GET_OBJECT(dmSpriteDefinitionList)
        case 0x48: GET_OBJECT(dmSpriteInstanceList)
        case 0x49: GET_OBJECT(dmTrackDefinitionList)
        case 0x4a: GET_OBJECT(dmTrackInstanceList)
        case 0x4e: GET_OBJECT(dmRGBTrackDefinitionList)
        case 0x4f: GET_OBJECT(dmRGBTrackInstanceList)
        case 0x50: GET_OBJECT(fontTextureList)
        case 0x51: GET_OBJECT(stringSpriteList)
        case 0x53: GET_OBJECT(allocationPoolList)
        }
    }
    return result;
}
