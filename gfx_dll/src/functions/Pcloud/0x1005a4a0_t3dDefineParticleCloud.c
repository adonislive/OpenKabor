// COMPILE_FLAGS: /O2
/* 0x1005a4a0 _t3dDefineParticleCloud: gives the particle cloud definition (type 0x4c) with this tag. If the world has none, it makes one, puts
   it in the world's list and dictionary and shares its blit sprite definition. If the tag is already there, that definition comes back
   as it is, whatever the other arguments say, or 0 when the tag belongs to something else. blit: what the particles are drawn with (0: none).
   The other arguments go to the fields of the same names, see PCloudDefBase in Pcloudbase.h. */
#include "Pcloud.h"

PCloudDef* __cdecl _t3dDefineParticleCloud(T3D_WORLD* world, char* tag, int particleType, int flags, unsigned int count,
                                           float gravityStrength, T3D_XYZ* gravity, T3D_XYZ* min, T3D_XYZ* max, int spawnType,
                                           int duration, T3D_XYZ* spawnMin, T3D_XYZ* spawnMax, T3D_XYZ* spawnNormal, float spawnRadius,
                                           float spawnAngle, int lifespan, float velocityScale, unsigned int spawnRate, float spawnScale,
                                           T3D_RGB* color, BlitSpriteDefinition* blit)
{
    PCloudDef* definition;
    PCloudDef* found;

    found = (PCloudDef*)t3dGetPointerFromDictionary(world, tag);
    if (found != NULL) {
        if (found->type != 0x4c)
            found = NULL;
        return found;
    }
    else if ((definition = (PCloudDef*)t3dAllocateMemory(sizeof(PCloudDef))) != NULL) {
        t3dInitParticleCloudDefBase(&definition->base, particleType, flags, count, gravityStrength, gravity, min, max, spawnType, duration,
                                    spawnMin, spawnMax, spawnNormal, spawnRadius, spawnAngle, lifespan, velocityScale, spawnRate, spawnScale, color);
        definition->type = 0x4c;
        definition->flags = 0;
        definition->shareCount = 1;
        definition->blitSpriteDefinition = blit;
        if (blit != NULL)
            t3dShareObject(blit);
        definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (definition->tag == NULL) {
            if (blit != NULL)
                t3dUnshareObject(blit);
            t3dFreeMemory(definition);
            return NULL;
        }
        strcpy(definition->tag, tag);
        if (_t3dAddItemToList(world, definition)) {
            t3dFreeMemory(definition->tag);
            if (blit != NULL)
                t3dUnshareObject(blit);
            t3dFreeMemory(definition);
            return NULL;
        }
        if (t3dAddEntryToDictionary(world, definition) < 0) {
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            if (blit != NULL)
                t3dUnshareObject(blit);
            t3dFreeMemory(definition);
            return NULL;
        }
    }
    return definition;
}
