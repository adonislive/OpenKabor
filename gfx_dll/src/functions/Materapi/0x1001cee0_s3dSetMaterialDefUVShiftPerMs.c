/* 0x1001cee0 s3dSetMaterialDefUVShiftPerMs: sets how far the texture moves in a millisecond, as parts of its width and height. `world`
   is not used. Gives 0. */
#include "Materapi.h"

int __cdecl s3dSetMaterialDefUVShiftPerMs(T3D_WORLD* world, MaterialDefinition* material, float u, float v)   /* 0x1001cee0 */
{
    material->uShiftPerMs = u;
    material->vShiftPerMs = v;
    return 0;
}
