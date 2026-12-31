/* 0x1001cca0 s3dDefineMaterial: makes a material, in the memory given or in new memory: render method 7, ambient scalar 1, no simple
   sprite, not two-sided, with a texture that stands still; never fails. */
#include "Materapi.h"

MaterialDefinition* __cdecl s3dDefineMaterial(T3D_WORLD* world, void* memory, const char* tag)   /* 0x1001cca0 */
{
    MaterialDefinition* material;

    if (memory) {
        material = (MaterialDefinition*)memory;
    } else {
        unsigned int size = sizeof(MaterialDefinition);

        if (tag)
            size += strlen(tag) + 1;
        material = (MaterialDefinition*)t3dAllocateMemory(size);
        if (!material)
            return 0;
    }
    material->type = 0x45;
    material->tag = 0;
    material->flags = 0;
    material->shareCount = 0;
    material->renderMethod = 7;
    material->pen = 0;
    material->constantIntensity = 0.0f;
    material->ambientScalar = 1.0f;
    material->twoSided = 0;
    material->simpleSprite = 0;
    material->uShiftPerMs = 0.0f;
    material->vShiftPerMs = 0.0f;
    material->uShift = 0;
    material->vShift = 0;
    if (memory)
        material->flags |= 0x20;
    if (tag) {
        material->tag = (char*)(material + 1);
        strcpy(material->tag, tag);
    } else {
        material->tag = 0;
    }
    if (_t3dAddItemToList(world, material))
        goto failed;
    if (tag && t3dAddEntryToDictionary(world, material) < 0) {
        _t3dRemoveItemFromList(world, material);
        goto failed;
    }
    return material;

failed:
    if (material && !memory)
        t3dFreeMemory(material);
    return 0;
}
