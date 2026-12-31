/* ItemList.h -- the world's lists, one for each type of object. The name is ours, from the DLL's own message "AddItemToList:
   Cannot expand BMInfo list ...". How a list works is told in World.h. */
#ifndef ITEMLIST_H
#define ITEMLIST_H

#include "Object.h"

/* One line for each list: its type, then the world's fields with the number of objects, the room in the list, the first free place
   and the list itself. The lines stand in the order of the DLL's code (0x1001ae50 and the functions after it). */
#define EACH_LIST(LIST) \
    LIST(0x03, numSphereListDefinitions, maxSphereListDefinitions, firstFreeSphereListDefinition, sphereListDefinitionList)  /* sphere list definitions */ \
    LIST(0x04, numSphereListInstances, maxSphereListInstances, firstFreeSphereListInstance, sphereListInstanceList)  /* sphere lists */ \
    LIST(0x01, numPolyhedronDefinitions, maxPolyhedronDefinitions, firstFreePolyhedronDefinition, polyhedronDefinitionList)  /* polyhedron definitions */ \
    LIST(0x02, numPolyhedronInstances, maxPolyhedronInstances, firstFreePolyhedronInstance, polyhedronInstanceList)  /* polyhedrons */ \
    LIST(0x05, numSimpleSpriteDefinitions, maxSimpleSpriteDefinitions, firstFreeSimpleSpriteDefinition, \
         simpleSpriteDefinitionList)  /* simple sprite definitions */ \
    LIST(0x06, numSimpleSpriteInstances, maxSimpleSpriteInstances, firstFreeSimpleSpriteInstance, simpleSpriteInstanceList)  /* simple sprites */ \
    LIST(0x07, numBlitSpriteDefinitions, maxBlitSpriteDefinitions, firstFreeBlitSpriteDefinition, blitSpriteDefinitionList)  /* blit sprite definitions */ \
    LIST(0x08, numBlitSpriteInstances, maxBlitSpriteInstances, firstFreeBlitSpriteInstance, blitSpriteInstanceList)  /* blit sprites */ \
    LIST(0x09, num2DSpriteDefinitions, max2DSpriteDefinitions, firstFree2DSpriteDefinition, sprite2DDefinitionList)  /* 2D sprite definitions */ \
    LIST(0x0a, num2DSpriteInstances, max2DSpriteInstances, firstFree2DSpriteInstance, sprite2DInstanceList)  /* 2D sprites */ \
    LIST(0x0b, num3DSpriteDefinitions, max3DSpriteDefinitions, firstFree3DSpriteDefinition, sprite3DDefinitionList)  /* 3D sprite definitions */ \
    LIST(0x0c, num3DSpriteInstances, max3DSpriteInstances, firstFree3DSpriteInstance, sprite3DInstanceList)  /* 3D sprites */ \
    LIST(0x11, numCompositeSpriteDefinitions, maxCompositeSpriteDefinitions, firstFreeCompositeSpriteDefinition, \
         compositeSpriteDefinitionList)  /* composite sprite definitions */ \
    LIST(0x12, numCompositeSpriteInstances, maxCompositeSpriteInstances, firstFreeCompositeSpriteInstance, \
         compositeSpriteInstanceList)  /* composite sprites */ \
    LIST(0x13, numHierarchicalSpriteDefinitions, maxHierarchicalSpriteDefinitions, firstFreeHierarchicalSpriteDefinition, \
         hierarchicalSpriteDefinitionList)  /* hierarchical sprite definitions */ \
    LIST(0x14, numHierarchicalSpriteInstances, maxHierarchicalSpriteInstances, firstFreeHierarchicalSpriteInstance, \
         hierarchicalSpriteInstanceList)  /* hierarchical sprites */ \
    LIST(0x15, numTrackDefinitions, maxTrackDefinitions, firstFreeTrackDefinition, trackDefinitionList)  /* track definitions */ \
    LIST(0x16, numTrackInstances, maxTrackInstances, firstFreeTrackInstance, trackInstanceList)  /* tracks */ \
    LIST(0x17, numActorDefinitions, maxActorDefinitions, firstFreeActorDefinition, actorDefinitionList)  /* actor definitions */ \
    LIST(0x18, numActorInstances, maxActorInstances, firstFreeActorInstance, actorInstanceList)  /* actors */ \
    LIST(0x4c, numParticleCloudDefinitions, maxParticleCloudDefinitions, firstFreeParticleCloudDefinition, \
         particleCloudDefinitionList)  /* particle cloud definitions */ \
    LIST(0x4d, numParticleCloudInstances, maxParticleCloudInstances, firstFreeParticleCloudInstance, particleCloudInstanceList)  /* particle clouds */ \
    LIST(0x19, numRegions, maxRegions, firstFreeRegion, regionList)  /* regions */ \
    LIST(0x1a, numAIs, maxAIs, firstFreeAI, aiList)  /* AIs */ \
    LIST(0x1b, numBMInfos, maxBMInfos, firstFreeBMInfo, bmInfoList)  /* bitmaps */ \
    LIST(0x1c, numLightDefinitions, maxLightDefinitions, firstFreeLightDefinition, lightDefinitionList)  /* light definitions */ \
    LIST(0x1d, numLightInstances, maxLightInstances, firstFreeLightInstance, lightInstanceList)  /* lights */ \
    LIST(0x1e, numPointLights, maxPointLights, firstFreePointLight, pointLightList)  /* point lights */ \
    LIST(0x1f, numDirectionalLights, maxDirectionalLights, firstFreeDirectionalLight, directionalLightList)  /* directional lights */ \
    LIST(0x23, numPalettes, maxPalettes, firstFreePalette, paletteList)  /* palettes */ \
    LIST(0x24, numType24Objects, maxType24Objects, firstFreeType24Object, type24ObjectList)  /* no name: nothing makes one, nor do the clients */ \
    LIST(0x44, numZones, maxZones, firstFreeZone, zoneList)  /* zones */ \
    LIST(0x45, numMaterials, maxMaterials, firstFreeMaterial, materialList)  /* materials */ \
    LIST(0x46, numMaterialPalettes, maxMaterialPalettes, firstFreeMaterialPalette, materialPaletteList)  /* material palettes */ \
    LIST(0x47, numDMSpriteDefinitions, maxDMSpriteDefinitions, firstFreeDMSpriteDefinition, dmSpriteDefinitionList)  /* DM sprite definitions */ \
    LIST(0x48, numDMSpriteInstances, maxDMSpriteInstances, firstFreeDMSpriteInstance, dmSpriteInstanceList)  /* DM sprites */ \
    LIST(0x49, numDMTrackDefinitions, maxDMTrackDefinitions, firstFreeDMTrackDefinition, dmTrackDefinitionList)  /* DM track definitions */ \
    LIST(0x4a, numDMTrackInstances, maxDMTrackInstances, firstFreeDMTrackInstance, dmTrackInstanceList)  /* DM tracks */ \
    LIST(0x4e, numDMRGBTrackDefinitions, maxDMRGBTrackDefinitions, firstFreeDMRGBTrackDefinition, dmRGBTrackDefinitionList)  /* DM RGB track definitions */ \
    LIST(0x4f, numDMRGBTrackInstances, maxDMRGBTrackInstances, firstFreeDMRGBTrackInstance, dmRGBTrackInstanceList)  /* DM RGB tracks */ \
    LIST(0x50, numFontTextures, maxFontTextures, firstFreeFontTexture, fontTextureList)  /* font textures */ \
    LIST(0x51, numStringSprites, maxStringSprites, firstFreeStringSprite, stringSpriteList)  /* string sprites */ \
    LIST(0x53, numAllocationPools, maxAllocationPools, firstFreeAllocationPool, allocationPoolList)  /* allocation pools */

#endif
