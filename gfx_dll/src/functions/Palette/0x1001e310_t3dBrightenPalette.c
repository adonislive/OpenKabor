/* 0x1001e310 t3dBrightenPalette: doubles red, green and blue of the palette's own colors (1 to 254, or 10 to 245 when it has the
   system's), up to 255. Gives 0. */
#include "Palette.h"

int __cdecl t3dBrightenPalette(Palette* palette)   /* 0x1001e310 */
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
        if (entry->peRed >= 128)
            entry->peRed = 255;
        else
            entry->peRed <<= 1;
        if (entry->peGreen >= 128)
            entry->peGreen = 255;
        else
            entry->peGreen <<= 1;
        if (entry->peBlue >= 128)
            entry->peBlue = 255;
        else
            entry->peBlue <<= 1;
    }
    palette->changed = 1;
    return 0;
}
