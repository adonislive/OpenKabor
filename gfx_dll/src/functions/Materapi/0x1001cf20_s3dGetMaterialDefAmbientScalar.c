/* 0x1001cf20 s3dGetMaterialDefAmbientScalar: the material's ambient scalar: how much of the ambient light it takes (1: all of it). */
#include "Materapi.h"

float __cdecl s3dGetMaterialDefAmbientScalar(T3D_WORLD* world, MaterialDefinition* material)   /* 0x1001cf20 */
{
    return material->ambientScalar;
}
