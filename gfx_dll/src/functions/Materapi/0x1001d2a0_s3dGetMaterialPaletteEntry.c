/* 0x1001d2a0 s3dGetMaterialPaletteEntry: the material at a place in the palette, from 0; whether there is such a place is not tested. */
#include "Materapi.h"

MaterialDefinition* __cdecl s3dGetMaterialPaletteEntry(T3D_WORLD* world, S3D_MATERIALPALETTE* palette, int entry)   /* 0x1001d2a0 */
{
    return palette->entries[entry];
}
