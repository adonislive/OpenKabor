/* 0x1001e800 t3dPaletteCreateReversePalette: makes the palette's own reverse palette (t3dPaletteBuildReversePalette 0x1001e540). Gives 0. */
#include "Palette.h"

int __cdecl t3dPaletteBuildReversePalette(Palette* palette, unsigned char* reverse, unsigned char first,
    unsigned char last, unsigned char pen, RGBQUAD* color);   /* 0x1001e540 */

int __cdecl t3dPaletteCreateReversePalette(Palette* palette, unsigned char first, unsigned char last, unsigned char pen, RGBQUAD* color)   /* 0x1001e800 */
{
    int result = 0;

    if (!palette->reversePalette) {
        palette->reversePalette = (unsigned char*)t3dAllocateMemory(0x8000);
        if (!palette->reversePalette)
            result = -49858;
    }
    if (!result)
        result = t3dPaletteBuildReversePalette(palette, palette->reversePalette, first, last, pen, color);
    return result;
}
