/* 0x1001e100 t3dApplyGammaCorrection: replaces red, green and blue of the palette's own colors (1 to 254, or 10 to 245 when it has the
   system's) by what the tables say. Each table has 256 values; with 0 for a table that part stays. Gives 0. */
#include "Palette.h"

int __cdecl t3dApplyGammaCorrection(Palette* palette, unsigned char* red, unsigned char* green, unsigned char* blue)   /* 0x1001e100 */
{
    PALETTEENTRY *entry, *end;

    if (palette->allColors) {
        entry = &palette->logPalette.palPalEntry[1];
        end = entry + 254;
    } else {
        entry = &palette->logPalette.palPalEntry[10];
        end = entry + 236;
    }
    for (; entry < end; entry++) {
        if (red)
            entry->peRed = red[entry->peRed];
        if (green)
            entry->peGreen = green[entry->peGreen];
        if (blue)
            entry->peBlue = blue[entry->peBlue];
    }
    palette->changed = 1;
    return 0;
}
