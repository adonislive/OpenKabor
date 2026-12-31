/* 0x10022da0 _t3dFlushList: destroys the objects of one type, all but those with flag 0x10; a bitmap with that flag only has its texture
   taken off the card's list. A definition's default instance is left to its definition. What is still used stays, but sphere lists,
   polyhedrons, actors, regions, zones, AIs, point lights, directional lights, palettes and string sprites go all the same. The regions'
   memory is one block and is freed whole; if the list holds no region, the number 1 of the next free place is freed as if it were that
   block: the DLL's own mistake. It doesn't happen in the game: eqgame flushes a world only after a zone's file was loaded, and each of
   those has regions. Gives what the last object destroyed gave (0 without one), or -49858 for a type it does not know. Named as in the
   Mac and PPC clients, flushWorldObjectsByType here before; the clients' _t3dFlushList has the same two parameters. */
#include "T3dflush.h"

int __cdecl _t3dFlushList(T3D_WORLD* world, T3D_DATATYPE type)   /* 0x10022da0 */
{
    unsigned int* count;
    unsigned int* room;
    unsigned int* firstFree;
    void*** place;
    void** list;
    unsigned int i;
    void* instance;
    int result = 0;

    switch (type) {
    case 0x03:                              /* sphere list definitions */
        count = &world->numSphereListDefinitions;
        room = &world->maxSphereListDefinitions;
        firstFree = &world->firstFreeSphereListDefinition;
        place = &world->sphereListDefinitionList;
        break;
    case 0x04:                              /* sphere lists */
        count = &world->numSphereListInstances;
        room = &world->maxSphereListInstances;
        firstFree = &world->firstFreeSphereListInstance;
        place = &world->sphereListInstanceList;
        break;
    case 0x01:                              /* polyhedron definitions */
        count = &world->numPolyhedronDefinitions;
        room = &world->maxPolyhedronDefinitions;
        firstFree = &world->firstFreePolyhedronDefinition;
        place = &world->polyhedronDefinitionList;
        break;
    case 0x02:                              /* polyhedrons */
        count = &world->numPolyhedronInstances;
        room = &world->maxPolyhedronInstances;
        firstFree = &world->firstFreePolyhedronInstance;
        place = &world->polyhedronInstanceList;
        break;
    case 0x05:                              /* simple sprite definitions */
        count = &world->numSimpleSpriteDefinitions;
        room = &world->maxSimpleSpriteDefinitions;
        firstFree = &world->firstFreeSimpleSpriteDefinition;
        place = &world->simpleSpriteDefinitionList;
        break;
    case 0x06:                              /* simple sprites */
        count = &world->numSimpleSpriteInstances;
        room = &world->maxSimpleSpriteInstances;
        firstFree = &world->firstFreeSimpleSpriteInstance;
        place = &world->simpleSpriteInstanceList;
        break;
    case 0x07:                              /* blit sprite definitions */
        count = &world->numBlitSpriteDefinitions;
        room = &world->maxBlitSpriteDefinitions;
        firstFree = &world->firstFreeBlitSpriteDefinition;
        place = &world->blitSpriteDefinitionList;
        break;
    case 0x08:                              /* blit sprites */
        count = &world->numBlitSpriteInstances;
        room = &world->maxBlitSpriteInstances;
        firstFree = &world->firstFreeBlitSpriteInstance;
        place = &world->blitSpriteInstanceList;
        break;
    case 0x09:                              /* 2D sprite definitions */
        count = &world->num2DSpriteDefinitions;
        room = &world->max2DSpriteDefinitions;
        firstFree = &world->firstFree2DSpriteDefinition;
        place = &world->sprite2DDefinitionList;
        break;
    case 0x0a:                              /* 2D sprites */
        count = &world->num2DSpriteInstances;
        room = &world->max2DSpriteInstances;
        firstFree = &world->firstFree2DSpriteInstance;
        place = &world->sprite2DInstanceList;
        break;
    case 0x0b:                              /* 3D sprite definitions */
        count = &world->num3DSpriteDefinitions;
        room = &world->max3DSpriteDefinitions;
        firstFree = &world->firstFree3DSpriteDefinition;
        place = &world->sprite3DDefinitionList;
        break;
    case 0x0c:                              /* 3D sprites */
        count = &world->num3DSpriteInstances;
        room = &world->max3DSpriteInstances;
        firstFree = &world->firstFree3DSpriteInstance;
        place = &world->sprite3DInstanceList;
        break;
    case 0x11:                              /* composite sprite definitions */
        count = &world->numCompositeSpriteDefinitions;
        room = &world->maxCompositeSpriteDefinitions;
        firstFree = &world->firstFreeCompositeSpriteDefinition;
        place = &world->compositeSpriteDefinitionList;
        break;
    case 0x12:                              /* composite sprites */
        count = &world->numCompositeSpriteInstances;
        room = &world->maxCompositeSpriteInstances;
        firstFree = &world->firstFreeCompositeSpriteInstance;
        place = &world->compositeSpriteInstanceList;
        break;
    case 0x13:                              /* hierarchical sprite definitions */
        count = &world->numHierarchicalSpriteDefinitions;
        room = &world->maxHierarchicalSpriteDefinitions;
        firstFree = &world->firstFreeHierarchicalSpriteDefinition;
        place = &world->hierarchicalSpriteDefinitionList;
        break;
    case 0x14:                              /* hierarchical sprites */
        count = &world->numHierarchicalSpriteInstances;
        room = &world->maxHierarchicalSpriteInstances;
        firstFree = &world->firstFreeHierarchicalSpriteInstance;
        place = &world->hierarchicalSpriteInstanceList;
        break;
    case 0x15:                              /* track definitions */
        count = &world->numTrackDefinitions;
        room = &world->maxTrackDefinitions;
        firstFree = &world->firstFreeTrackDefinition;
        place = &world->trackDefinitionList;
        break;
    case 0x16:                              /* tracks */
        count = &world->numTrackInstances;
        room = &world->maxTrackInstances;
        firstFree = &world->firstFreeTrackInstance;
        place = &world->trackInstanceList;
        break;
    case 0x17:                              /* actor definitions */
        count = &world->numActorDefinitions;
        room = &world->maxActorDefinitions;
        firstFree = &world->firstFreeActorDefinition;
        place = &world->actorDefinitionList;
        break;
    case 0x18:                              /* actors */
        count = &world->numActorInstances;
        room = &world->maxActorInstances;
        firstFree = &world->firstFreeActorInstance;
        place = &world->actorInstanceList;
        break;
    case 0x4c:                              /* particle cloud definitions */
        count = &world->numParticleCloudDefinitions;
        room = &world->maxParticleCloudDefinitions;
        firstFree = &world->firstFreeParticleCloudDefinition;
        place = &world->particleCloudDefinitionList;
        break;
    case 0x4d:                              /* particle clouds */
        count = &world->numParticleCloudInstances;
        room = &world->maxParticleCloudInstances;
        firstFree = &world->firstFreeParticleCloudInstance;
        place = &world->particleCloudInstanceList;
        break;
    case 0x19:                              /* regions */
        count = &world->numRegions;
        room = &world->maxRegions;
        firstFree = &world->firstFreeRegion;
        place = &world->regionList;
        break;
    case 0x1a:                              /* AIs */
        count = &world->numAIs;
        room = &world->maxAIs;
        firstFree = &world->firstFreeAI;
        place = &world->aiList;
        break;
    case 0x1b:                              /* bitmaps */
        count = &world->numBMInfos;
        room = &world->maxBMInfos;
        firstFree = &world->firstFreeBMInfo;
        place = &world->bmInfoList;
        break;
    case 0x1c:                              /* light definitions */
        count = &world->numLightDefinitions;
        room = &world->maxLightDefinitions;
        firstFree = &world->firstFreeLightDefinition;
        place = &world->lightDefinitionList;
        break;
    case 0x1d:                              /* lights */
        count = &world->numLightInstances;
        room = &world->maxLightInstances;
        firstFree = &world->firstFreeLightInstance;
        place = &world->lightInstanceList;
        break;
    case 0x1e:                              /* point lights */
        count = &world->numPointLights;
        room = &world->maxPointLights;
        firstFree = &world->firstFreePointLight;
        place = &world->pointLightList;
        break;
    case 0x1f:                              /* directional lights */
        count = &world->numDirectionalLights;
        room = &world->maxDirectionalLights;
        firstFree = &world->firstFreeDirectionalLight;
        place = &world->directionalLightList;
        break;
    case 0x23:                              /* palettes */
        count = &world->numPalettes;
        room = &world->maxPalettes;
        firstFree = &world->firstFreePalette;
        place = &world->paletteList;
        break;
    case 0x44:                              /* zones */
        count = &world->numZones;
        room = &world->maxZones;
        firstFree = &world->firstFreeZone;
        place = &world->zoneList;
        break;
    case 0x45:                              /* materials */
        count = &world->numMaterials;
        room = &world->maxMaterials;
        firstFree = &world->firstFreeMaterial;
        place = &world->materialList;
        break;
    case 0x46:                              /* material palettes */
        count = &world->numMaterialPalettes;
        room = &world->maxMaterialPalettes;
        firstFree = &world->firstFreeMaterialPalette;
        place = &world->materialPaletteList;
        break;
    case 0x47:                              /* DM sprite definitions */
        count = &world->numDMSpriteDefinitions;
        room = &world->maxDMSpriteDefinitions;
        firstFree = &world->firstFreeDMSpriteDefinition;
        place = &world->dmSpriteDefinitionList;
        break;
    case 0x48:                              /* DM sprites */
        count = &world->numDMSpriteInstances;
        room = &world->maxDMSpriteInstances;
        firstFree = &world->firstFreeDMSpriteInstance;
        place = &world->dmSpriteInstanceList;
        break;
    case 0x49:                              /* DM track definitions */
        count = &world->numDMTrackDefinitions;
        room = &world->maxDMTrackDefinitions;
        firstFree = &world->firstFreeDMTrackDefinition;
        place = &world->dmTrackDefinitionList;
        break;
    case 0x4a:                              /* DM tracks */
        count = &world->numDMTrackInstances;
        room = &world->maxDMTrackInstances;
        firstFree = &world->firstFreeDMTrackInstance;
        place = &world->dmTrackInstanceList;
        break;
    case 0x4e:                              /* DM RGB track definitions */
        count = &world->numDMRGBTrackDefinitions;
        room = &world->maxDMRGBTrackDefinitions;
        firstFree = &world->firstFreeDMRGBTrackDefinition;
        place = &world->dmRGBTrackDefinitionList;
        break;
    case 0x4f:                              /* DM RGB tracks */
        count = &world->numDMRGBTrackInstances;
        room = &world->maxDMRGBTrackInstances;
        firstFree = &world->firstFreeDMRGBTrackInstance;
        place = &world->dmRGBTrackInstanceList;
        break;
    case 0x50:                              /* font textures */
        count = &world->numFontTextures;
        room = &world->maxFontTextures;
        firstFree = &world->firstFreeFontTexture;
        place = &world->fontTextureList;
        break;
    case 0x51:                              /* string sprites */
        count = &world->numStringSprites;
        room = &world->maxStringSprites;
        firstFree = &world->firstFreeStringSprite;
        place = &world->stringSpriteList;
        break;
    case 0x53:                              /* allocation pools */
        count = &world->numAllocationPools;
        room = &world->maxAllocationPools;
        firstFree = &world->firstFreeAllocationPool;
        place = &world->allocationPoolList;
        break;
    default:
        return -49858;
    }
    list = *place;
    for (i = 0; i < *room; i++) {
        if ((unsigned int)list[i] > *room) {    /* an object; a free place holds the number of the next free one, at most *room */
            if (!(((T3D_OBJECT*)list[i])->flags & 0x10)) {
                switch (type) {
                case 0x03:
                    result = t3dUndefineSphereList(world, list[i]);
                    break;
                case 0x04:
                    if (((T3D_SPHERELISTINSTANCE*)list[i])->definition->defaultInstance != list[i])
                        result = t3dDestroySphereList(world, list[i]);
                    break;
                case 0x01:
                    result = t3dUndefinePolyhedron(world, list[i]);
                    break;
                case 0x02:
                    if (((T3D_POLYHEDRONINSTANCE*)list[i])->definition->defaultInstance != list[i])
                        result = t3dDestroyPolyhedron(world, list[i]);
                    break;
                case 0x05:
                    result = t3dUndefineSimpleSprite(world, list[i]);
                    break;
                case 0x06:
                    if (((SimpleSprite*)list[i])->definition->defaultInstance != list[i])
                        result = t3dDestroySimpleSprite(world, list[i]);
                    break;
                case 0x07:
                    result = t3dUndefineBlitSprite(world, list[i]);
                    break;
                case 0x08:
                    if (((BlitSprite*)list[i])->definition->defaultInstance != list[i])
                        result = t3dDestroyBlitSprite(world, list[i]);
                    break;
                case 0x09:
                    result = t3dUndefine2DSprite(world, list[i]);
                    break;
                case 0x0a:
                    if (((Sprite2D*)list[i])->definition->defaultInstance != list[i])
                        result = t3dDestroy2DSprite(world, list[i]);
                    break;
                case 0x0b:
                    result = t3dUndefine3DSprite(world, list[i]);
                    break;
                case 0x0c:
                    if (((Sprite3D*)list[i])->definition->defaultInstance != list[i])
                        result = t3dDestroy3DSprite(world, list[i]);
                    break;
                case 0x11:
                    result = t3dUndefineCompositeSprite(world, list[i]);
                    break;
                case 0x12:
                    if (((CompositeSprite*)list[i])->definition->defaultInstance != list[i])
                        result = t3dDestroyCompositeSprite(world, list[i]);
                    break;
                case 0x13:
                    result = t3dUndefineHierarchicalSprite(world, list[i]);
                    break;
                case 0x14:
                    if (((T3D_HIERARCHICALSPRITEINSTANCE*)list[i])->definition->defaultInstance != list[i])
                        result = t3dDestroyHierarchicalSprite(world, list[i]);
                    break;
                case 0x15:
                    result = t3dUndefineTrack(world, list[i]);
                    break;
                case 0x16:
                    instance = t3dGetTrackDefinitionDefaultInstance(t3dGetTrackDefinition(list[i]));
                    if (instance != list[i])
                        result = t3dDestroyTrack(world, list[i]);
                    break;
                case 0x17:
                    result = t3dUndefineActor(world, list[i]);
                    break;
                case 0x18:
                    if (((T3D_ACTORINSTANCE*)list[i])->definition->defaultInstance != list[i])
                        result = t3dDestroyActor(world, list[i]);
                    break;
                case 0x4c:
                    result = t3dUndefineParticleCloud(world, list[i]);
                    break;
                case 0x4d:
                    result = t3dDestroyParticleCloud(world, (struct T3D_PARTICLECLOUDINSTANCE**)&list[i]);
                    break;
                case 0x19:
                    result = _t3dDestroyRegion(world, list[i]);
                    break;
                case 0x1a:
                    result = t3dUndefineAI(world, list[i]);
                    break;
                case 0x1b:
                    result = t3dUndefineBMInfo(world, &list[i]);
                    break;
                case 0x1c:
                    result = t3dUndefineLight(world, list[i]);
                    break;
                case 0x1d:
                    if (((T3D_LIGHTINSTANCE*)list[i])->definition->defaultInstance != list[i])
                        result = t3dDestroyLight(world, list[i]);
                    break;
                case 0x1e:
                    result = t3dDestroyPointLight(world, list[i]);
                    break;
                case 0x1f:
                    ((T3D_OBJECT*)list[i])->shareCount = 0;
                    result = t3dDestroyDirectionalLight(world, list[i]);
                    break;
                case 0x23:
                    result = t3dDestroyPalette(world, list[i]);
                    break;
                case 0x44:
                    result = t3dDestroyZone(world, list[i]);
                    break;
                case 0x45:
                    result = s3dUndefineMaterial(world, list[i]);
                    break;
                case 0x46:
                    result = s3dDestroyMaterialPalette(world, list[i]);
                    break;
                case 0x47:
                    result = s3dUndefineDMSprite(world, list[i]);
                    break;
                case 0x48:
                    result = s3dDestroyDMSprite(world, list[i]);
                    break;
                case 0x49:
                    result = s3dUndefineDMTrack(world, list[i]);
                    break;
                case 0x4a:
                    result = s3dDestroyDMTrack(world, list[i]);
                    break;
                case 0x4e:
                    result = s3dUndefineDMRGBTrack(world, list[i]);
                    break;
                case 0x4f:
                    result = s3dDestroyDMRGBTrack(world, list[i]);
                    break;
                case 0x50:
                    result = s3dDestroyFontTexture(world, list[i]);
                    break;
                case 0x51:
                    result = s3dDestroyStringSprite(world, list[i]);
                    break;
                case 0x53:
                    result = s3dDestroyAllocationPool(world, list[i]);
                    break;
                }
            } else if (type == 0x1b) {
                t3dReleaseCachedTexture(list[i]);
            }
        }
    }
    if (type == 0x19) {                     /* the regions are one block */
        t3dFreeMemory(list[0]);
        *count = 0;
        *firstFree = 0;
        for (i = 0; i < *room; i++)
            list[i] = (void*)(i + 1);
    }
    return result;
}
