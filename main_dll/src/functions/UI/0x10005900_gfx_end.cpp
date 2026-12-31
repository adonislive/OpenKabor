#include <stdlib.h>
#include "UI.h"

// 0x10005900 -- ends the interface: clears the screen, deletes the fonts and frees all surfaces
void __cdecl gfx_end()
{
    UISurface *image;

    surface_fillcolor(screenSurface, 0);   // 0x1005e1b0
    gfx_update();
    surface_fillcolor(screenSurface, 0);   // 0x1005e1b0
    gfx_update();
    surface_fillcolor(screenSurface, 0);   // 0x1005e1b0
    DeleteObject(boldFontWestern);   // 0x1005e1e0
    DeleteObject(smallFontWestern);   // 0x1005e1d8
    DeleteObject(normalFontWestern);   // 0x1005e1d4
    DeleteObject(largeFontWestern);   // 0x1005e1dc
    DeleteObject(smallBoldFontWestern);   // 0x1005e1e4
    DeleteObject(boldFontJapanese);   // 0x1005e1f4
    DeleteObject(smallFontJapanese);   // 0x1005e1ec
    DeleteObject(normalFontJapanese);   // 0x1005e1e8
    DeleteObject(largeFontJapanese);   // 0x1005e1f0
    DeleteObject(smallBoldFontJapanese);   // 0x1005e1f8
    DeleteObject(boldFontKorean);   // 0x1005e208
    DeleteObject(smallFontKorean);   // 0x1005e200
    DeleteObject(normalFontKorean);   // 0x1005e1fc
    DeleteObject(largeFontKorean);   // 0x1005e204
    DeleteObject(smallBoldFontKorean);   // 0x1005e20c
    while (surfaces.first != 0) {   // 0x1005e188
        image = (UISurface *)removeLinkedListNode(&surfaces, surfaces.first);   // 0x1005e188
        if (image->front == 0)
            image->surface->Release();
        free(image);
    }
    screenSurface = 0;   // 0x1005e1b0
}
