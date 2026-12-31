/* 0x1001e4f0 t3dSetPaletteReversePalette: copies a reverse palette (0x8000 bytes, see Palette.h) into the palette. Gives 0. */
#include "Palette.h"

#include <string.h>

int __cdecl t3dSetPaletteReversePalette(Palette* palette, unsigned char* reverse)   /* 0x1001e4f0 */
{
    int result = 0;

    if (!palette->reversePalette) {
        palette->reversePalette = (unsigned char*)t3dAllocateMemory(0x8000);
        if (!palette->reversePalette)
            result = -49858;
    }
    if (!result)
        memcpy(palette->reversePalette, reverse, 0x8000);
    return result;
}
