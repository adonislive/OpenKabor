/* 0x1001ceb0 s3dSetMaterialDefAmbientScalar: sets the material's ambient scalar: how much of the ambient light it takes (1: all of it),
   when its render method uses that light. `world` is not used. Gives 0. */
#include "Materapi.h"

int __cdecl s3dSetMaterialDefAmbientScalar(T3D_WORLD* world, MaterialDefinition* material, float scalar)   /* 0x1001ceb0 */
{
    material->ambientScalar = scalar;
    return 0;
}
