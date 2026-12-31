/* 0x1001ce70 s3dSetMaterialDefSimpleSprite: gives the material another simple sprite, its texture (0: none). The old one has one user
   less, the new one one more; neither is freed. `world` is not used. Gives 0. */
#include "Materapi.h"

int __cdecl s3dSetMaterialDefSimpleSprite(T3D_WORLD* world, MaterialDefinition* material, T3D_OBJECT* sprite)   /* 0x1001ce70 */
{
    if (material->simpleSprite && material->simpleSprite->type)
        t3dUnshareObject(material->simpleSprite);
    material->simpleSprite = sprite;
    if (sprite && sprite->type)
        t3dShareObject(sprite);
    return 0;
}
