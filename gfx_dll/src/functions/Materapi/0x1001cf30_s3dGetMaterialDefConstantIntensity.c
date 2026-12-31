/* 0x1001cf30 s3dGetMaterialDefConstantIntensity: the material's constant intensity: how bright it is, from 0 to 1, when its render method
   lights it evenly. */
#include "Materapi.h"

float __cdecl s3dGetMaterialDefConstantIntensity(T3D_WORLD* world, MaterialDefinition* material)   /* 0x1001cf30 */
{
    return material->constantIntensity;
}
