/* 0x1001cf00 s3dGetMaterialDefRenderMethod: how the material is drawn (the numbers: s3dSetMaterialDefRenderMethod 0x1001ce20). The DLL
   exports the same code as s3dGetNumMaterialPaletteEntries too. */
#include "Materapi.h"

unsigned int __cdecl s3dGetMaterialDefRenderMethod(T3D_WORLD* world, MaterialDefinition* material)   /* 0x1001cf00 */
{
    return material->renderMethod;
}
