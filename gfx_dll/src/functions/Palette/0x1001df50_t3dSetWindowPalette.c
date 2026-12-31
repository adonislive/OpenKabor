/* 0x1001df50 t3dSetWindowPalette: gives the system the colors of a palette for a window, after making the Windows palette anew if the
   colors changed; the window's own palette is selected again at the end. Gives 0, -49858 when Windows can't make the palette. */
#include "Palette.h"

int __cdecl t3dSetWindowPalette(HWND window, Palette* palette)   /* 0x1001df50 */
{
    HPALETTE old;
    HDC dc;

    if (palette->changed) {
        if (palette->handle) {
            UnrealizeObject(palette->handle);
            DeleteObject(palette->handle);
        }
        palette->handle = CreatePalette((LOGPALETTE*)&palette->logPalette);
        if (!palette->handle)
            return -49858;
        palette->changed = 0;
    } else
        UnrealizeObject(palette->handle);
    dc = GetDC(window);
    old = SelectPalette(dc, palette->handle, FALSE);
    RealizePalette(dc);
    SelectPalette(dc, old, FALSE);
    ReleaseDC(window, dc);
    return 0;
}
