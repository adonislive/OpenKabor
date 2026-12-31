/* 0x1001d0d0 s3dDuplicateMaterialPalette: makes a copy of a palette, without its tag; each material has one user more. The copy's
   animated stays 0, so s3dUpdateMaterialPaletteAnimations 0x100508d0 passes over it until an entry is set. Gives the copy. What the code
   does without memory (it gives back 0 or a copy already freed) never happens: t3dAllocateMemory 0x10081140 ends the program instead. */
#include "Materapi.h"

S3D_MATERIALPALETTE* __cdecl s3dDuplicateMaterialPalette(T3D_WORLD* world, S3D_MATERIALPALETTE* from)   /* 0x1001d0d0 */
{
    S3D_MATERIALPALETTE* palette;
    unsigned int i;

    palette = (S3D_MATERIALPALETTE*)t3dAllocateMemory(sizeof(S3D_MATERIALPALETTE));
    if (palette) {
        palette->type = 0x46;
        palette->tag = 0;
        palette->flags = 0;
        palette->shareCount = 0;
        palette->numEntries = from->numEntries;
        palette->entries = (MaterialDefinition**)t3dAllocateMemory(from->numEntries * sizeof(MaterialDefinition*));
        if (!palette->entries) {
            t3dFreeMemory(palette);
            return palette;
        }
        memcpy(palette->entries, from->entries, from->numEntries * sizeof(MaterialDefinition*));
        if (from->tints) {
            palette->tints = (T3D_RGB*)t3dAllocateMemory(from->numEntries * sizeof(T3D_RGB));
            if (!palette->tints) {
                t3dFreeMemory(palette->entries);
                t3dFreeMemory(palette);
                return palette;
            }
            memcpy(palette->tints, from->tints, from->numEntries * sizeof(T3D_RGB));
        } else {
            palette->tints = 0;
        }
        if (_t3dAddItemToList(world, palette)) {
            if (palette->tints)
                t3dFreeMemory(palette->tints);
            t3dFreeMemory(palette->entries);
            t3dFreeMemory(palette);
            return 0;
        }
        for (i = 0; i < palette->numEntries; i++)
            t3dShareObject(palette->entries[i]);
    }
    return palette;
}
