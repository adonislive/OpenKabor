/* 0x1001cf10 s3dGetMaterialDefSimpleSprite: the material's simple sprite, its texture, or 0. */
#include "Materapi.h"

T3D_OBJECT* __cdecl s3dGetMaterialDefSimpleSprite(T3D_WORLD* world, MaterialDefinition* material)   /* 0x1001cf10 */
{
    return material->simpleSprite;
}
