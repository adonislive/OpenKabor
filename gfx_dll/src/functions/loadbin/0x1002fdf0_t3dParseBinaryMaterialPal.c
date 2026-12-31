/* 0x1002fdf0 _t3dParseBinaryMaterialPal: fragment type 0x31, a material palette: the materials of a mesh. Gives the palette from
   s3dCreateMaterialPalette 0x1001cf90, 0 when that gives none. */
#include "WorldFile.h"

typedef struct BinaryMaterialPal {
    int tag;
    unsigned int flags;                 /* 0x04: by its place, as in the other fragments; not used here, and 0 in all of the game's files */
    unsigned int numMaterials;          /* 0x08 */
    int materials[1];                   /* 0x0C */
} BinaryMaterialPal;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
T3D_OBJECT* __cdecl s3dCreateMaterialPalette(T3D_WORLD* world, unsigned int count, void** materials, int tinted);   /* 0x1001cf90 */

T3D_OBJECT* __cdecl _t3dParseBinaryMaterialPal(T3D_BINARYLOADCONTEXT* file)   /* 0x1002fdf0 */
{
    BinaryMaterialPal* fragment = (BinaryMaterialPal*)file->fragment;
    int* data = fragment->materials;
    T3D_OBJECT* palette = 0;
    void** materials = (void**)t3dAllocateMemory(fragment->numMaterials * 4 + 4);
    unsigned int i;

    if (materials) {
        for (i = 0; i < fragment->numMaterials; i++) {
            materials[i] = getReference(file, *data);
            data++;
        }
        palette = s3dCreateMaterialPalette(file->world, fragment->numMaterials, materials, 1);
        if (!palette) {
            t3dFreeMemory(materials);
            return palette;
        }
        t3dFreeMemory(materials);
        setFragmentTag(file, palette, fragment->tag);
        if (file->loadFlags)
            palette->flags |= 0x10;
    }
    return palette;
}
