/* 0x1001e190 t3dCyclePaletteEntries: moves count colors from first on by one place, up or down; the one at the end goes round. Gives 0,
   -49858 for colors that are not the palette's own. In a palette with the system's colors 236 to 245 are refused too, although they are
   its own: the DLL's own mistake. */
#include "Palette.h"

int __cdecl t3dCyclePaletteEntries(Palette* palette, unsigned int first, unsigned int count, int up)   /* 0x1001e190 */
{
    PALETTEENTRY *from, *to, *entry;
    PALETTEENTRY saved;
    int result = 0;

    if (palette->allColors) {
        if (!count || !first || first + count > 255) {
            result = -49858;
            goto done;
        }
    } else {
        if (!count || first <= 9 || first + count > 236) {
            result = -49858;
            goto done;
        }
    }
    from = &palette->logPalette.palPalEntry[first];
    to = from + count - 1;
    if (up) {
        saved = *to;
        for (entry = to; entry > from; entry--)
            *entry = entry[-1];
        *from = saved;
    } else {
        saved = *from;
        for (entry = from; entry < to; entry++)
            *entry = entry[1];
        *to = saved;
    }
    palette->changed = 1;
done:
    return result;
}
