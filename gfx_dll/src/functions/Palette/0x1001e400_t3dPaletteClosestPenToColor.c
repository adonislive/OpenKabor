/* 0x1001e400 t3dPaletteClosestPenToColor: the number of the color in a palette that is closest to a color, by the sum of the squares of the
   differences; the first and the last ten don't count when they are the system's. */
#include "Palette.h"

unsigned char __cdecl t3dPaletteClosestPenToColor(Palette* palette, unsigned char red, unsigned char green, unsigned char blue)   /* 0x1001e400 */
{
    PALETTEENTRY *entry, *end;
    unsigned int distance, least = 0xffffffff;
    unsigned char pen, closest;
    int r, g, b;

    if (palette->allColors) {
        entry = palette->logPalette.palPalEntry;
        end = &palette->logPalette.palPalEntry[256];
        pen = 0;
    } else {
        entry = &palette->logPalette.palPalEntry[10];
        end = &palette->logPalette.palPalEntry[246];
        pen = 10;
    }
    for (; entry < end; entry++) {
        r = entry->peRed - red;
        g = entry->peGreen - green;
        b = entry->peBlue - blue;
        distance = r * r + g * g + b * b;
        if (distance < least) {
            closest = pen;
            if (!distance)
                break;
            least = distance;
        }
        pen++;
    }
    return closest;
}
