/* 0x1001ddc0 t3dDuplicatePalette: makes a copy of a palette, without a tag; `world` may be 0, then the copy is in no world's list. Never
   fails. If the world refused the copy, the memory of its reverse palette would not be freed; _t3dAddItemToList 0x1001b540 never refuses a
   palette, so that doesn't happen. */
#include "Palette.h"

#include <string.h>

int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                   /* 0x1001b540 */

Palette* __cdecl t3dDuplicatePalette(T3D_WORLD* world, Palette* original)   /* 0x1001ddc0 */
{
    Palette* palette = (Palette*)t3dAllocateMemory(sizeof(Palette));

    if (palette) {
        palette->type = 0x23;
        palette->tag = 0;
        palette->flags = 0;
        palette->allColors = original->allColors;
        palette->changed = 1;
        palette->handle = 0;
        palette->logPalette = original->logPalette;
        if (!original->reversePalette)
            palette->reversePalette = 0;
        else {
            palette->reversePalette = (unsigned char*)t3dAllocateMemory(0x8000);
            if (!palette->reversePalette) {
                t3dFreeMemory(palette);
                return 0;
            }
            memcpy(palette->reversePalette, original->reversePalette, 0x8000);
        }
        if (world) {
            if (_t3dAddItemToList(world, palette) < 0) {
                t3dFreeMemory(palette);
                return 0;
            }
        } else
            palette->number = -1;
    }
    return palette;
}
