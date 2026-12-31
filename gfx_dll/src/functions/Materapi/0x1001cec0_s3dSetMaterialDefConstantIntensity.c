/* 0x1001cec0 s3dSetMaterialDefConstantIntensity: sets the material's constant intensity: how bright it is, from 0 to 1, when its render
   method lights it evenly. `world` is not used. Gives 0. */
#include "Materapi.h"

int __cdecl s3dSetMaterialDefConstantIntensity(T3D_WORLD* world, MaterialDefinition* material, float intensity)   /* 0x1001cec0 */
{
    material->constantIntensity = intensity;
    return 0;
}
