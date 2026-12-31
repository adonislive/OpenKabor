/* 0x1001dbb0 t3dCreatePalette: makes a palette from the colors of a .bmp file, in a pack file or, when pack is 0, on its own.
   all: 1: only the first and the last color (black and white) are fixed; 0: the first and the last ten are the system's. world may be 0.
   Gives 0 when the file can't be opened or read, is no .bmp or has no table of colors. From a file with fewer than 255 colors (all 0:
   246) it also takes what follows them: the DLL's own mistake. */
#include "Palette.h"

typedef struct FastFilePack FastFilePack;     /* an open pack file, FastFile.h */

BYTE* __cdecl _t3dFastFileReadDib(FastFilePack* pack, char* name);               /* 0x100726f0 */
BYTE* __cdecl _t3dReadDib(char* name);                                              /* 0x10072590 */
WORD __cdecl _t3dDIBNumColors(BYTE* dib);                                           /* 0x100726a0 */
DWORD __cdecl _t3dGetDibInfoHeaderSize(BYTE* dib);                                  /* 0x10072580 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                   /* 0x1001b540 */

Palette* __cdecl t3dCreatePalette(T3D_WORLD* world, FastFilePack* pack, char* name, int all)   /* 0x1001dbb0 */
{
    Palette* palette = (Palette*)t3dAllocateMemory(sizeof(Palette));
    Palette* result = 0;
    PALETTEENTRY *entries, *to, *end;
    RGBQUAD* from;
    BYTE* dib;
    HDC dc;
    int colors;

    if (palette) {
        palette->type = 0x23;
        palette->tag = 0;
        palette->flags = 0;
        palette->allColors = all;
        palette->changed = 1;
        palette->handle = 0;
        palette->reversePalette = 0;
        entries = palette->logPalette.palPalEntry;
        dc = GetDC(0);
        GetSystemPaletteEntries(dc, 0, 256, entries);
        ReleaseDC(0, dc);
        if (pack) {
            dib = _t3dFastFileReadDib(pack, name);
            if (!dib) {
                t3dFreeMemory(palette);
                result = 0;
                goto done;
            }
        } else {
            dib = _t3dReadDib(name);
            if (!dib) {
                t3dFreeMemory(palette);
                result = 0;
                goto done;
            }
        }
        colors = _t3dDIBNumColors(dib);
        if (!colors) {
            t3dFreeMemory(dib);
            t3dFreeMemory(palette);
            result = 0;
            goto done;
        }
        palette->logPalette.palVersion = 0x300;
        if (colors > 256)
            palette->logPalette.palNumEntries = 256;
        else
            palette->logPalette.palNumEntries = colors;
        from = (RGBQUAD*)(dib + _t3dGetDibInfoHeaderSize(dib));
        to = entries;
        to->peRed = 0;
        to->peGreen = 0;
        to->peBlue = 0;
        to->peFlags = 0;
        to++;
        if (all) {
            if (colors > 254)
                colors = 254;
            from++;
        } else {
            PALETTEENTRY* last;

            for (last = &entries[246], end = last + 9; last < end; last++)
                last->peFlags = 0;
            for (end = to + 9; to < end; to++)
                to->peFlags = 0;
            if (colors > 236)
                colors = 236;
            from += 10;
        }
        for (end = to + colors; to < end; to++, from++) {
            to->peRed = from->rgbRed;
            to->peGreen = from->rgbGreen;
            to->peBlue = from->rgbBlue;
            to->peFlags = PC_NOCOLLAPSE;
        }
        t3dFreeMemory(dib);
        entries[255].peRed = 255;
        entries[255].peGreen = 255;
        entries[255].peBlue = 255;
        entries[255].peFlags = 0;
        if (world) {
            if (_t3dAddItemToList(world, palette) < 0) {
                t3dFreeMemory(palette);
                goto done;
            }
        } else
            palette->number = -1;
    }
    result = palette;
done:
    return result;
}
