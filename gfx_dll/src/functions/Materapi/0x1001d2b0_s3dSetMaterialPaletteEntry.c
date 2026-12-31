/* 0x1001d2b0 s3dSetMaterialPaletteEntry: puts another material at a place in the palette, from 0; whether there is such a place is not
   tested. The old one has one user less, the new one one more; neither is freed. Gives 0. */
#include "Materapi.h"

int __cdecl s3dSetMaterialPaletteEntry(T3D_WORLD* world, S3D_MATERIALPALETTE* palette, int entry, MaterialDefinition* material)   /* 0x1001d2b0 */
{
    palette->animated = 1;
    t3dUnshareObject(palette->entries[entry]);
    palette->entries[entry] = material;
    t3dShareObject(material);
    return 0;
}
