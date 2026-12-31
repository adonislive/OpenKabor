/* 0x1001cdb0 s3dUndefineMaterial: frees a material nothing uses, and its simple sprite when nothing else uses that; memory that the
   caller gave (flag 0x20) is not freed. Gives 0, or -49858 while the material is still used. */
#include "Materapi.h"

int __cdecl s3dUndefineMaterial(T3D_WORLD* world, MaterialDefinition* material)   /* 0x1001cdb0 */
{
    int result;

    if (material->shareCount) {
        result = -49858;
        goto done;
    }
    if (material->simpleSprite && material->simpleSprite->type) {
        t3dUnshareObject(material->simpleSprite);
        t3dDestroySimpleSprite(world, material->simpleSprite);
    }
    if (material->flags & 1)
        t3dRemoveEntryFromDictionary(world, material->tag);
    result = _t3dRemoveItemFromList(world, material);
    if (!(material->flags & 0x20))
        t3dFreeMemory(material);
done:
    return result;
}
