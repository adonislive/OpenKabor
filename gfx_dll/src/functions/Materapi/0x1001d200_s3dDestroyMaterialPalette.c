/* 0x1001d200 s3dDestroyMaterialPalette: frees a palette nothing uses. Its materials have one user less each; none of them is freed.
   Gives 0, or -49858 while the palette is still used. */
#include "Materapi.h"

int __cdecl s3dDestroyMaterialPalette(T3D_WORLD* world, S3D_MATERIALPALETTE* palette)   /* 0x1001d200 */
{
    int result;
    unsigned int i;

    if (palette->shareCount)
        return -49858;
    if (palette->flags & 1)
        t3dRemoveEntryFromDictionary(world, palette->tag);
    result = _t3dRemoveItemFromList(world, palette);
    for (i = 0; i < palette->numEntries; i++)
        t3dUnshareObject(palette->entries[i]);
    t3dFreeMemory(palette->entries);
    if (palette->tints)
        t3dFreeMemory(palette->tints);
    if (palette->tag)
        t3dFreeMemory(palette->tag);
    t3dFreeMemory(palette);
    return result;
}
