/* 0x1001e240 t3dGetPaletteEntry: one color of a palette. Gives 0, -49858 when index is above 255. */
#include "Palette.h"

int __cdecl t3dGetPaletteEntry(Palette* palette, unsigned int index, unsigned char* red, unsigned char* green, unsigned char* blue)   /* 0x1001e240 */
{
    int result = 0;

    if (index > 255)
        result = -49858;
    else {
        *red = palette->logPalette.palPalEntry[index].peRed;
        *green = palette->logPalette.palPalEntry[index].peGreen;
        *blue = palette->logPalette.palPalEntry[index].peBlue;
    }
    return result;
}
