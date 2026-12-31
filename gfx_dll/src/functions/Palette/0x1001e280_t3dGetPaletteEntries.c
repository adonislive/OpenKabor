/* 0x1001e280 t3dGetPaletteEntries: copies count colors of a palette, from first on, to entries. Gives 0, -49858 when they go beyond 256. */
#include "Palette.h"

#include <string.h>

int __cdecl t3dGetPaletteEntries(Palette* palette, unsigned int first, unsigned int count, PALETTEENTRY* entries)   /* 0x1001e280 */
{
    int result = 0;

    if (first + count > 256)
        result = -49858;
    else {
        if (count > 0)
            memcpy(entries, &palette->logPalette.palPalEntry[first], count * sizeof(PALETTEENTRY));
    }
    return result;
}
