/* 0x1001cf90 s3dCreateMaterialPalette: makes a palette with a copy of the caller's list of `count` materials, each of which has one user
   more. With `tinted` each entry has a tint, white at first. Gives the palette. What the code does without memory (it gives back 0 or a
   palette already freed, or goes on with one) never happens: t3dAllocateMemory 0x10081140 ends the program instead. */
#include "Materapi.h"

S3D_MATERIALPALETTE* __cdecl s3dCreateMaterialPalette(T3D_WORLD* world, unsigned int count, MaterialDefinition** materials, int tinted)   /* 0x1001cf90 */
{
    S3D_MATERIALPALETTE* palette;
    unsigned int i;

    palette = (S3D_MATERIALPALETTE*)t3dAllocateMemory(sizeof(S3D_MATERIALPALETTE));
    if (palette) {
        palette->type = 0x46;
        palette->tag = 0;
        palette->flags = 0;
        palette->shareCount = 0;
        palette->lastUpdateTime = world->time;
        palette->animated = 1;
        palette->numEntries = count;
        palette->entries = (MaterialDefinition**)t3dAllocateMemory(count * sizeof(MaterialDefinition*));
        if (!palette->entries) {
            t3dFreeMemory(palette);
            return palette;
        }
        memcpy(palette->entries, materials, count * sizeof(MaterialDefinition*));
        if (tinted) {
            palette->tints = (T3D_RGB*)t3dAllocateMemory(count * sizeof(T3D_RGB));
            if (!palette->tints) {
                t3dFreeMemory(palette->entries);
                t3dFreeMemory(palette);
            }
            for (i = 0; i < count; i++) {
                palette->tints[i].r = 0xff;
                palette->tints[i].g = 0xff;
                palette->tints[i].b = 0xff;
            }
        } else {
            palette->tints = 0;
        }
        if (_t3dAddItemToList(world, palette)) {
            if (tinted)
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
