/* 0x1002c910 _t3dParseBinaryCompositeSpriteDef: fragment type 0x0E, a composite sprite's definition. Gives the definition from
   _t3dDefineCompositeSprite 0x100112f0, 0 when that gives none. */
#include <string.h>
#include "WorldFile.h"
#include "Csprite.h"

typedef struct BinaryCompositeSpriteDef {
    int tag;
    unsigned int flags;                 /* 0x04: 1, 2, 4, 8: what data begins with; 0x40: it skips frames when it is late */
    unsigned int numFrames;             /* 0x08 */
    unsigned int numComponents;         /* 0x0C */
    int collisionVolume;                /* 0x10 */
    int data[1];                        /* 0x14: 1: the center, 2: the radius, 4: the current frame, 8: the update interval; then the
                                           components' sprites and their transforms */
} BinaryCompositeSpriteDef;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
CompositeSpriteDefinition* __cdecl _t3dDefineCompositeSprite(T3D_WORLD* world, const char* tag, unsigned int frameCount,
    unsigned int componentCount, int* transforms, unsigned int frame, unsigned int interval, int skipFrames, CompositeComponent* components,
    T3D_XYZ* center, void* volume, float radius);   /* 0x100112f0 */

CompositeSpriteDefinition* __cdecl _t3dParseBinaryCompositeSpriteDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002c910 */
{
    BinaryCompositeSpriteDef* fragment = (BinaryCompositeSpriteDef*)file->fragment;
    int* data = fragment->data;
    void* volume;
    T3D_XYZ center;
    float radius;
    int currentFrame, updateInterval;
    CompositeComponent* components;
    CompositeComponent* component;
    CompositeComponent* end;
    CompositeSpriteDefinition* definition;

    if (fragment->collisionVolume)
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
    if (fragment->flags & 4)
        currentFrame = *data++;
    else
        currentFrame = 0;
    if (fragment->flags & 8)
        updateInterval = *data++;
    else
        updateInterval = 1;
    components = (CompositeComponent*)t3dAllocateMemory(fragment->numComponents * sizeof(CompositeComponent));
    if (!components)
        return 0;
    end = components + fragment->numComponents;
    for (component = components; component < end; component++) {
        component->sprite = getReference(file, *data);
        data++;
    }
    definition = _t3dDefineCompositeSprite(file->world, getFragmentTag(file, fragment->tag), fragment->numFrames, fragment->numComponents,
        data, currentFrame, updateInterval, (fragment->flags >> 6) & 1, components, &center, volume, radius);
    if (!definition) {
        t3dDestroyVolume(file->world, volume);
        t3dFreeMemory(components);
    } else if (file->loadFlags) {
        definition->flags |= 0x10;
        definition->defaultInstance->flags |= 0x10;
        return definition;
    }
    return definition;
}
