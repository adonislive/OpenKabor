/* 0x1001cf00 s3dGetNumMaterialPaletteEntries: how many materials it has. s3dGetMaterialDefRenderMethod has the same code; the linker kept
   one copy. */
#include "Materapi.h"

unsigned int __cdecl s3dGetNumMaterialPaletteEntries(T3D_WORLD* world, S3D_MATERIALPALETTE* palette)   /* 0x1001cf00 */
{
    return palette->numEntries;
}
