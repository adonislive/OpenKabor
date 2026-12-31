/* 0x1001e3a0 t3dDimPalette: halves red, green and blue of the palette's own colors (1 to 254, or 10 to 245 when it has the system's).
   Gives 0. */
#include "Palette.h"

int __cdecl t3dDimPalette(Palette* palette)   /* 0x1001e3a0 */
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
        entry->peRed >>= 1;
        entry->peGreen >>= 1;
        entry->peBlue >>= 1;
    }
    palette->changed = 1;
    return 0;
}
