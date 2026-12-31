/* 0x1001e2c0 t3dSetPaletteEntry: sets one color of a palette. Gives 0, -49858 for the first and the last one and for an index
   above 255; the other colors of the system are not refused. */
#include "Palette.h"

int __cdecl t3dSetPaletteEntry(Palette* palette, unsigned int index, unsigned char red, unsigned char green, unsigned char blue)   /* 0x1001e2c0 */
{
    int result = 0;

    if (!index || index >= 255)
        result = -49858;
    else {
        palette->logPalette.palPalEntry[index].peRed = red;
        palette->logPalette.palPalEntry[index].peGreen = green;
        palette->logPalette.palPalEntry[index].peBlue = blue;
        palette->changed = 1;
    }
    return result;
}
