/* 0x10026030 t3dGetWorldObjectList: all objects of one type that the world has. Returns how many, 0 for a type it doesn't know; *objects:
   the list, in new memory, or 0 without any. The objects that only stand for their definitions are left out. The free places of the
   world's list are put in rising order on the way.
   The DLL's own mistake: for lights (0x1d) it starts with the first free place of the light definitions, not of the lights. Then it can
   leave a light out, take the number of a free place for a light, which crashes, or read on past the end of the list; and the sorting can
   change the light definitions' own first free place. Neither the DLL nor eqgame calls it. */
#include "Object.h"
#include "Zoneapi.h"
#include "Sphrlist.h"
#include "Polyhdrn.h"
#include "Ssprite.h"
#include "BSprite.h"
#include "2dsprite.h"
#include "3dsprite.h"
#include "Csprite.h"
#include "Hsprite.h"
#include "Lightapi.h"

/* is an object the one that stands for its definition? The list holds pointers and numbers alike. Our name */
#define IS_DEFAULT_INSTANCE(type, object) ((unsigned int)((type*)(object))->definition->defaultInstance == (object))

T3D_TRACKDEFINITION* __cdecl t3dGetTrackDefinition(T3D_TRACKINSTANCE* track);                       /* 0x1000af50 */
T3D_TRACKINSTANCE* __cdecl t3dGetTrackDefinitionDefaultInstance(T3D_TRACKDEFINITION* definition);  /* 0x10024920 */

unsigned int __cdecl t3dGetWorldObjectList(T3D_WORLD* world, int type, unsigned int** objects)   /* 0x10026030 */
{
    unsigned int count, room, index, next, number, nextFree;
    unsigned int *list, *first, *link, *object, *end;
    unsigned int instance;
    int swapped;

    switch (type) {
    case 0x03:                                          /* sphere list definitions */
        count = world->numSphereListDefinitions;
        first = &world->firstFreeSphereListDefinition;
        list = (unsigned int*)world->sphereListDefinitionList;
        room = world->maxSphereListDefinitions;
        break;
    case 0x04:                                          /* sphere lists */
        count = world->numSphereListInstances;
        if (count > world->numSphereListDefinitions)
            count -= world->numSphereListDefinitions;
        else
            count = 0;
        first = &world->firstFreeSphereListInstance;
        list = (unsigned int*)world->sphereListInstanceList;
        room = world->maxSphereListInstances;
        break;
    case 0x01:                                          /* polyhedron definitions */
        count = world->numPolyhedronDefinitions;
        first = &world->firstFreePolyhedronDefinition;
        list = (unsigned int*)world->polyhedronDefinitionList;
        room = world->maxPolyhedronDefinitions;
        break;
    case 0x02:                                          /* polyhedrons */
        count = world->numPolyhedronInstances;
        if (count > world->numPolyhedronDefinitions)
            count -= world->numPolyhedronDefinitions;
        else
            count = 0;
        first = &world->firstFreePolyhedronInstance;
        list = (unsigned int*)world->polyhedronInstanceList;
        room = world->maxPolyhedronInstances;
        break;
    case 0x05:                                          /* simple sprite definitions */
        count = world->numSimpleSpriteDefinitions;
        first = &world->firstFreeSimpleSpriteDefinition;
        list = (unsigned int*)world->simpleSpriteDefinitionList;
        room = world->maxSimpleSpriteDefinitions;
        break;
    case 0x06:                                          /* simple sprites */
        count = world->numSimpleSpriteInstances;
        if (count > world->numSimpleSpriteDefinitions)
            count -= world->numSimpleSpriteDefinitions;
        else
            count = 0;
        first = &world->firstFreeSimpleSpriteInstance;
        list = (unsigned int*)world->simpleSpriteInstanceList;
        room = world->maxSimpleSpriteInstances;
        break;
    case 0x07:                                          /* blit sprite definitions */
        count = world->numBlitSpriteDefinitions;
        first = &world->firstFreeBlitSpriteDefinition;
        list = (unsigned int*)world->blitSpriteDefinitionList;
        room = world->maxBlitSpriteDefinitions;
        break;
    case 0x08:                                          /* blit sprites */
        count = world->numBlitSpriteInstances;
        if (count > world->numBlitSpriteDefinitions)
            count -= world->numBlitSpriteDefinitions;
        else
            count = 0;
        first = &world->firstFreeBlitSpriteInstance;
        list = (unsigned int*)world->blitSpriteInstanceList;
        room = world->maxBlitSpriteInstances;
        break;
    case 0x09:                                          /* 2D sprite definitions */
        count = world->num2DSpriteDefinitions;
        first = &world->firstFree2DSpriteDefinition;
        list = (unsigned int*)world->sprite2DDefinitionList;
        room = world->max2DSpriteDefinitions;
        break;
    case 0x0a:                                          /* 2D sprites */
        count = world->num2DSpriteInstances;
        if (count > world->num2DSpriteDefinitions)
            count -= world->num2DSpriteDefinitions;
        else
            count = 0;
        first = &world->firstFree2DSpriteInstance;
        list = (unsigned int*)world->sprite2DInstanceList;
        room = world->max2DSpriteInstances;
        break;
    case 0x0b:                                          /* 3D sprite definitions */
        count = world->num3DSpriteDefinitions;
        first = &world->firstFree3DSpriteDefinition;
        list = (unsigned int*)world->sprite3DDefinitionList;
        room = world->max3DSpriteDefinitions;
        break;
    case 0x0c:                                          /* 3D sprites */
        count = world->num3DSpriteInstances;
        if (count > world->num3DSpriteDefinitions)
            count -= world->num3DSpriteDefinitions;
        else
            count = 0;
        first = &world->firstFree3DSpriteInstance;
        list = (unsigned int*)world->sprite3DInstanceList;
        room = world->max3DSpriteInstances;
        break;
    case 0x11:                                          /* composite sprite definitions */
        count = world->numCompositeSpriteDefinitions;
        first = &world->firstFreeCompositeSpriteDefinition;
        list = (unsigned int*)world->compositeSpriteDefinitionList;
        room = world->maxCompositeSpriteDefinitions;
        break;
    case 0x12:                                          /* composite sprites */
        count = world->numCompositeSpriteInstances;
        if (count > world->numCompositeSpriteDefinitions)
            count -= world->numCompositeSpriteDefinitions;
        else
            count = 0;
        first = &world->firstFreeCompositeSpriteInstance;
        list = (unsigned int*)world->compositeSpriteInstanceList;
        room = world->maxCompositeSpriteInstances;
        break;
    case 0x13:                                          /* hierarchical sprite definitions */
        count = world->numHierarchicalSpriteDefinitions;
        first = &world->firstFreeHierarchicalSpriteDefinition;
        list = (unsigned int*)world->hierarchicalSpriteDefinitionList;
        room = world->maxHierarchicalSpriteDefinitions;
        break;
    case 0x14:                                          /* hierarchical sprites */
        count = world->numHierarchicalSpriteInstances;
        if (count > world->numHierarchicalSpriteDefinitions)
            count -= world->numHierarchicalSpriteDefinitions;
        else
            count = 0;
        first = &world->firstFreeHierarchicalSpriteInstance;
        list = (unsigned int*)world->hierarchicalSpriteInstanceList;
        room = world->maxHierarchicalSpriteInstances;
        break;
    case 0x15:                                          /* track definitions */
        count = world->numTrackDefinitions;
        first = &world->firstFreeTrackDefinition;
        list = (unsigned int*)world->trackDefinitionList;
        room = world->maxTrackDefinitions;
        break;
    case 0x16:                                          /* tracks */
        count = world->numTrackInstances;
        if (count > world->numTrackDefinitions)
            count -= world->numTrackDefinitions;
        else
            count = 0;
        first = &world->firstFreeTrackInstance;
        list = (unsigned int*)world->trackInstanceList;
        room = world->maxTrackInstances;
        break;
    case 0x17:                                          /* actor definitions */
        count = world->numActorDefinitions;
        first = &world->firstFreeActorDefinition;
        list = (unsigned int*)world->actorDefinitionList;
        room = world->maxActorDefinitions;
        break;
    case 0x18:                                          /* actors */
        count = world->numActorInstances;
        if (count > world->numActorDefinitions)
            count -= world->numActorDefinitions;
        else
            count = 0;
        first = &world->firstFreeActorInstance;
        list = (unsigned int*)world->actorInstanceList;
        room = world->maxActorInstances;
        break;
    case 0x19:                                          /* regions */
        count = world->numRegions;
        first = &world->firstFreeRegion;
        list = (unsigned int*)world->regionList;
        room = world->maxRegions;
        break;
    case 0x1a:                                          /* AIs */
        count = world->numAIs;
        first = &world->firstFreeAI;
        list = (unsigned int*)world->aiList;
        room = world->maxAIs;
        break;
    case 0x1b:                                          /* bitmaps */
        count = world->numBMInfos;
        first = &world->firstFreeBMInfo;
        list = (unsigned int*)world->bmInfoList;
        room = world->maxBMInfos;
        break;
    case 0x1c:                                          /* light definitions */
        count = world->numLightDefinitions;
        first = &world->firstFreeLightDefinition;
        list = (unsigned int*)world->lightDefinitionList;
        room = world->maxLightDefinitions;
        break;
    case 0x1d:                                          /* lights */
        count = world->numLightInstances;
        if (count > world->numLightDefinitions)
            count -= world->numLightDefinitions;
        else
            count = 0;
        first = &world->firstFreeLightDefinition;                      /* the light definitions' first free place: the DLL's own mistake */
        list = (unsigned int*)world->lightInstanceList;
        room = world->maxLightInstances;
        break;
    case 0x1e:                                          /* point lights */
        count = world->numPointLights;
        first = &world->firstFreePointLight;
        list = (unsigned int*)world->pointLightList;
        room = world->maxPointLights;
        break;
    case 0x1f:                                          /* directional lights */
        count = world->numDirectionalLights;
        first = &world->firstFreeDirectionalLight;
        list = (unsigned int*)world->directionalLightList;
        room = world->maxDirectionalLights;
        break;
    case 0x23:                                          /* palettes */
        count = world->numPalettes;
        first = &world->firstFreePalette;
        list = (unsigned int*)world->paletteList;
        room = world->maxPalettes;
        break;
    case 0x24:                                          /* nothing makes these (World.h) */
        count = world->numType24Objects;
        first = &world->firstFreeType24Object;
        list = (unsigned int*)world->type24ObjectList;
        room = world->maxType24Objects;
        break;
    case 0x44:                                          /* zones */
        count = world->numZones;
        first = &world->firstFreeZone;
        list = (unsigned int*)world->zoneList;
        room = world->maxZones;
        break;
    case 0x4c:                                          /* particle cloud definitions */
        count = world->numParticleCloudDefinitions;
        first = &world->firstFreeParticleCloudDefinition;
        list = (unsigned int*)world->particleCloudDefinitionList;
        room = world->maxParticleCloudDefinitions;
        break;
    case 0x4d:                                          /* particle clouds */
        count = world->numParticleCloudInstances;
        first = &world->firstFreeParticleCloudInstance;
        list = (unsigned int*)world->particleCloudInstanceList;
        room = world->maxParticleCloudInstances;
        break;
    case 0x45:                                          /* materials */
        count = world->numMaterials;
        first = &world->firstFreeMaterial;
        list = (unsigned int*)world->materialList;
        room = world->maxMaterials;
        break;
    case 0x46:                                          /* material palettes */
        count = world->numMaterialPalettes;
        first = &world->firstFreeMaterialPalette;
        list = (unsigned int*)world->materialPaletteList;
        room = world->maxMaterialPalettes;
        break;
    case 0x47:                                          /* DM sprite definitions */
        count = world->numDMSpriteDefinitions;
        first = &world->firstFreeDMSpriteDefinition;
        list = (unsigned int*)world->dmSpriteDefinitionList;
        room = world->maxDMSpriteDefinitions;
        break;
    case 0x48:                                          /* DM sprites */
        count = world->numDMSpriteInstances;
        first = &world->firstFreeDMSpriteInstance;
        list = (unsigned int*)world->dmSpriteInstanceList;
        room = world->maxDMSpriteInstances;
        break;
    case 0x49:                                          /* DM track definitions */
        count = world->numDMTrackDefinitions;
        first = &world->firstFreeDMTrackDefinition;
        list = (unsigned int*)world->dmTrackDefinitionList;
        room = world->maxDMTrackDefinitions;
        break;
    case 0x4a:                                          /* DM tracks */
        count = world->numDMTrackInstances;
        first = &world->firstFreeDMTrackInstance;
        list = (unsigned int*)world->dmTrackInstanceList;
        room = world->maxDMTrackInstances;
        break;
    case 0x4e:                                          /* DM RGB track definitions */
        count = world->numDMRGBTrackDefinitions;
        first = &world->firstFreeDMRGBTrackDefinition;
        list = (unsigned int*)world->dmRGBTrackDefinitionList;
        room = world->maxDMRGBTrackDefinitions;
        break;
    case 0x4f:                                          /* DM RGB tracks */
        count = world->numDMRGBTrackInstances;
        first = &world->firstFreeDMRGBTrackInstance;
        list = (unsigned int*)world->dmRGBTrackInstanceList;
        room = world->maxDMRGBTrackInstances;
        break;
    case 0x50:                                          /* font textures */
        count = world->numFontTextures;
        first = &world->firstFreeFontTexture;
        list = (unsigned int*)world->fontTextureList;
        room = world->maxFontTextures;
        break;
    case 0x51:                                          /* string sprites */
        count = world->numStringSprites;
        first = &world->firstFreeStringSprite;
        list = (unsigned int*)world->stringSpriteList;
        room = world->maxStringSprites;
        break;
    case 0x53:                                          /* allocation pools */
        count = world->numAllocationPools;
        first = &world->firstFreeAllocationPool;
        list = (unsigned int*)world->allocationPoolList;
        room = world->maxAllocationPools;
        break;
    default:
        count = 0;
        break;
    }
    if (!count) {
        *objects = 0;
    } else {
        *objects = (unsigned int*)t3dAllocateMemory(count * sizeof(unsigned int));
        if (!*objects)
            return 0;
        do {
            swapped = 0;
            link = first;
            index = *first;
            while (index < room) {                          /* puts the chain of free places in rising order */
                next = list[index];
                if (next < index) {
                    list[index] = list[next];
                    *link = next;
                    link = &list[next];
                    list[next] = index;
                    swapped = 1;
                } else {
                    link = &list[index];
                    index = next;
                }
            }
        } while (swapped);
        nextFree = *first;
        number = 0;
        object = *objects;
        end = object + count;
        while (object < end) {
            if (number >= nextFree) {
                nextFree = *list;                           /* a free place: holds the number of the next one */
            } else {
                switch (type) {
                case 0x04:
                    if (!IS_DEFAULT_INSTANCE(T3D_SPHERELISTINSTANCE, *list))
                        *object++ = *list;
                    break;
                case 0x02:
                    if (!IS_DEFAULT_INSTANCE(T3D_POLYHEDRONINSTANCE, *list))
                        *object++ = *list;
                    break;
                case 0x06:
                    if (!IS_DEFAULT_INSTANCE(SimpleSprite, *list))
                        *object++ = *list;
                    break;
                case 0x08:
                    if (!IS_DEFAULT_INSTANCE(BlitSprite, *list))
                        *object++ = *list;
                    break;
                case 0x0a:
                    if (!IS_DEFAULT_INSTANCE(Sprite2D, *list))
                        *object++ = *list;
                    break;
                case 0x0c:
                    if (!IS_DEFAULT_INSTANCE(Sprite3D, *list))
                        *object++ = *list;
                    break;
                case 0x12:
                    if (!IS_DEFAULT_INSTANCE(CompositeSprite, *list))
                        *object++ = *list;
                    break;
                case 0x14:
                    if (!IS_DEFAULT_INSTANCE(T3D_HIERARCHICALSPRITEINSTANCE, *list))
                        *object++ = *list;
                    break;
                case 0x16:
                    instance = (unsigned int)t3dGetTrackDefinitionDefaultInstance(t3dGetTrackDefinition((T3D_TRACKINSTANCE*)*list));
                    if (instance != *list)
                        *object++ = *list;
                    break;
                case 0x18:
                    if (!IS_DEFAULT_INSTANCE(T3D_ACTORINSTANCE, *list))
                        *object++ = *list;
                    break;
                case 0x1d:
                    if (!IS_DEFAULT_INSTANCE(T3D_LIGHTINSTANCE, *list))
                        *object++ = *list;
                    break;
                default:
                    *object++ = *list;
                    break;
                }
            }
            list++;
            number++;
        }
    }
    return count;
}
