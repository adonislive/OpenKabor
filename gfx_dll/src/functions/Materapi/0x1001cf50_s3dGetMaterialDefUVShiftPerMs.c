/* 0x1001cf50 s3dGetMaterialDefUVShiftPerMs: copies to `u` and `v` how far the texture moves in a millisecond, as parts of its width and
   height. Gives 0. */
#include "Materapi.h"

int __cdecl s3dGetMaterialDefUVShiftPerMs(T3D_WORLD* world, MaterialDefinition* material, float* u, float* v)   /* 0x1001cf50 */
{
    *u = material->uShiftPerMs;
    *v = material->vShiftPerMs;
    return 0;
}
