/* 0x1001ced0 s3dSetMaterialDefTwoSided: sets whether the material is two-sided (not 0: it is). `world` is not used. Gives 0. */
#include "Materapi.h"

int __cdecl s3dSetMaterialDefTwoSided(T3D_WORLD* world, MaterialDefinition* material, int twoSided)   /* 0x1001ced0 */
{
    material->twoSided = twoSided;
    return 0;
}
