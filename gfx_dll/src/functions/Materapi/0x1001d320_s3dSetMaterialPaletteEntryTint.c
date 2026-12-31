/* 0x1001d320 s3dSetMaterialPaletteEntryTint: sets the tint of an entry. Gives 0, or -49858 for a palette without tints. The three limits
   do nothing: a byte is never above 255. */
#include "Materapi.h"

int __cdecl s3dSetMaterialPaletteEntryTint(T3D_WORLD* world, S3D_MATERIALPALETTE* palette, int entry, T3D_RGB* tint)   /* 0x1001d320 */
{
    if (palette->tints) {
        palette->tints[entry] = *tint;
        if (palette->tints[entry].r > 255)
            palette->tints[entry].r = 255;
        if (palette->tints[entry].g > 255)
            palette->tints[entry].g = 255;
        if (palette->tints[entry].b > 255)
            palette->tints[entry].b = 255;
        return 0;
    }
    return -49858;
}
