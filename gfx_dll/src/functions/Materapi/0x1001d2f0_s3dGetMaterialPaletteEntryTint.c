/* 0x1001d2f0 s3dGetMaterialPaletteEntryTint: copies the tint of an entry to `tint`. Gives 0, or -49858 for a palette without tints. */
#include "Materapi.h"

int __cdecl s3dGetMaterialPaletteEntryTint(T3D_WORLD* world, S3D_MATERIALPALETTE* palette, int entry, T3D_RGB* tint)   /* 0x1001d2f0 */
{
    if (palette->tints) {
        *tint = palette->tints[entry];
        return 0;
    }
    return -49858;
}
