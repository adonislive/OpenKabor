/* 0x1001cf40 s3dGetMaterialDefTwoSided: whether the material is two-sided (not 0: it is). */
#include "Materapi.h"

int __cdecl s3dGetMaterialDefTwoSided(T3D_WORLD* world, MaterialDefinition* material)   /* 0x1001cf40 */
{
    return material->twoSided;
}
