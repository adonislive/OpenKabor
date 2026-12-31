/* 0x1001dea0 t3dDestroyPalette: frees a palette and takes it out of the world. Gives what _t3dRemoveItemFromList gives; without a
   world it gives back a variable that was never set: the DLL's own mistake. */
#include "Palette.h"

int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);   /* 0x10012860 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                /* 0x1001bc40 */

int __cdecl t3dDestroyPalette(T3D_WORLD* world, Palette* palette)   /* 0x1001dea0 */
{
    int result;

    if (palette->field_424)
        t3dFreeMemory(palette->field_424);
    if (palette->field_428)
        t3dFreeMemory(palette->field_428);
    if (palette->reversePalette)
        t3dFreeMemory(palette->reversePalette);
    if (palette->handle) {
        UnrealizeObject(palette->handle);
        DeleteObject(palette->handle);
    }
    if (world) {
        if (palette->flags & 1)
            t3dRemoveEntryFromDictionary(world, palette->tag);
        result = _t3dRemoveItemFromList(world, palette);
    }
    if (palette->tag)
        t3dFreeMemory(palette->tag);
    t3dFreeMemory(palette);
    return result;
}
