/* 0x1001e540 t3dPaletteBuildReversePalette: for each of 32 * 32 * 32 colors (5 bits each of blue, green and red) the closest pen from
   first to last; pen: the one for color itself, if there is one. The system's colors are left out where the palette has them. Gives 0,
   or -49858 without memory. What it already got would not be freed then; t3dAllocateMemory 0x10081140 never gives 0 for less than 100 MB
   (it ends the program when memory runs out), so that doesn't happen. */
#include "Palette.h"

int __cdecl t3dPaletteBuildReversePalette(Palette* palette, unsigned char* reverse, unsigned char first,
    unsigned char last, unsigned char pen, RGBQUAD* color)   /* 0x1001e540 */
{
    PALETTEENTRY *from, *end, *entry;
    unsigned int *reds, *greens, *blues, *red, *green, *blue, *row, *r, *g, *b;
    unsigned int distance, least, i, j, k, n;
    unsigned char *out, number, closest;

    if (!palette->allColors) {
        if (first < 10)
            first = 10;
        if (last > 245)
            last = 245;
    }
    from = &palette->logPalette.palPalEntry[first];
    end = &palette->logPalette.palPalEntry[last + 1];
    reds = (unsigned int*)t3dAllocateMemory(32 * 256 * sizeof(unsigned int));
    if (!reds)
        return -49858;
    greens = (unsigned int*)t3dAllocateMemory(32 * 256 * sizeof(unsigned int));
    if (!greens)
        return -49858;
    blues = (unsigned int*)t3dAllocateMemory(32 * 256 * sizeof(unsigned int));
    if (!blues)
        return -49858;
    for (i = 0, row = reds; i < 256; i += 8, row += 256) {
        for (entry = from, r = row; entry < end; entry++, r++)
            *r = (entry->peRed - i) * (entry->peRed - i);
    }
    for (i = 0, row = greens; i < 256; i += 8, row += 256) {
        for (entry = from, g = row; entry < end; entry++, g++)
            *g = (entry->peGreen - i) * (entry->peGreen - i);
    }
    for (i = 0, row = blues; i < 256; i += 8, row += 256) {
        for (entry = from, b = row; entry < end; entry++, b++)
            *b = (entry->peBlue - i) * (entry->peBlue - i);
    }
    out = reverse;
    for (i = 0, blue = blues; i < 32; i++, blue += 256) {
        for (j = 0, green = greens; j < 32; j++, green += 256) {
            for (k = 0, red = reds; k < 32; k++, red += 256) {
                number = first;
                least = 0xffffffff;
                for (entry = from, n = 0, g = green, b = blue; entry < end; entry++, number++, n++, g++, b++) {
                    distance = *g + *b + red[n];
                    if (distance < least) {
                        closest = number;
                        least = distance;
                    }
                }
                *out++ = closest;
            }
        }
    }
    t3dFreeMemory(reds);
    t3dFreeMemory(greens);
    t3dFreeMemory(blues);
    if (color)
        reverse[(((color->rgbBlue & 0xf8) << 5) | (color->rgbGreen & 0xf8)) << 2 | (color->rgbRed >> 3)] = pen;
    return 0;
}
