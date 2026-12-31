#include <stdlib.h>
#include "UI.h"

// 0x10005520 gfx_init (the DLL's own name, from its error text) -- makes the screen's surface from the back buffer, finds the color format, makes
// all fonts and loads the mouse cursor
UISurface * __cdecl gfx_init()
{
    IDirectDrawSurface *back;
    DDSCAPS caps;
    DDCOLORKEY key;
    HDC dc;
    UISurface *screen;

    back = 0;
    caps.dwCaps = DDSCAPS_BACKBUFFER;
    if (uiPrimarySurface->GetAttachedSurface(&caps, &back) != 0) {   // 0x1005e1ac
        showErrorMessageAndExit(eqText.strings[ERROR_GFX_INIT_FAILED]);   // 0x1007ff60
        return 0;
    }
    initializeLinkedList(&surfaces);   // 0x1005e188
    initializeLinkedList(&waitingEvents);   // 0x1005e158
    screen = (UISurface *)malloc(sizeof(UISurface));
    if (screen != 0) {
        screen->width = 0x280;
        screen->height = 0x1e0;
        screen->bitsPerPixel = 0x10;
        screen->surface = back;
        screen->front = uiPrimarySurface;   // 0x1005e1ac
        initializeLinkedList(&screen->children);
        insertLinkedListNodeAfter(&surfaces, 0, screen);   // 0x1005e188
    }
    if (!GetRGB16(screen, &colorFormat)) {   // 0x1005e1a0
        showErrorMessageAndExit(eqText.strings[ERROR_RGB16_FAILED]);   // 0x1007ff60
        return 0;
    }
    key.dwColorSpaceLowValue = convertRGBToPixelFormat(0xff, 0, 0xff);
    key.dwColorSpaceHighValue = convertRGBToPixelFormat(0xff, 0, 0xff);
    screen->surface->SetColorKey(DDCKEY_SRCBLT, &key);
    screen->surface->GetDC(&dc);
    largeFontWestern = CreateFontA(0x19, 0, 0, 0, 0, 0, 0, 0, ANSI_CHARSET, 0, 0, 0, 0, "Arial");   // 0x1005e1dc
    boldFontWestern = CreateFontA(0x14, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, ANSI_CHARSET, 0, 0, 0, 0, "Arial");   // 0x1005e1e0
    normalFontWestern = CreateFontA(0xe, 0, 0, 0, 0, 0, 0, 0, ANSI_CHARSET, 0, 0, 0, 0, "Arial");   // 0x1005e1d4
    smallFontWestern = CreateFontA(0xc, 0, 0, 0, 0, 0, 0, 0, ANSI_CHARSET, 0, 0, 0, 0, "Arial");   // 0x1005e1d8
    smallBoldFontWestern = CreateFontA(0x10, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, ANSI_CHARSET, 0, 0, 0, 0, "Arial");   // 0x1005e1e4
    largeFontJapanese = CreateFontA(0x15, 0, 0, 0, 0, 0, 0, 0, SHIFTJIS_CHARSET, 0, 0, 0, 0, "MS Mincho");   // 0x1005e1f0
    boldFontJapanese = CreateFontA(0x10, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, SHIFTJIS_CHARSET, 0, 0, 0, 0, "MS Mincho");   // 0x1005e1f4
    normalFontJapanese = CreateFontA(0xa, 0, 0, 0, 0, 0, 0, 0, SHIFTJIS_CHARSET, 0, 0, 0, 0, "MS Mincho");   // 0x1005e1e8
    smallFontJapanese = CreateFontA(0x8, 0, 0, 0, 0, 0, 0, 0, SHIFTJIS_CHARSET, 0, 0, 0, 0, "MS Mincho");   // 0x1005e1ec
    smallBoldFontJapanese = CreateFontA(0xc, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, SHIFTJIS_CHARSET, 0, 0, 0, 0, "MS Mincho");   // 0x1005e1f8
    largeFontKorean = CreateFontA(0x19, 0, 0, 0, 0, 0, 0, 0, HANGUL_CHARSET, 0, 0, 0, 0, "Batang");   // 0x1005e204
    boldFontKorean = CreateFontA(0x14, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, HANGUL_CHARSET, 0, 0, 0, 0, "Batang");   // 0x1005e208
    normalFontKorean = CreateFontA(0xe, 0, 0, 0, 0, 0, 0, 0, HANGUL_CHARSET, 0, 0, 0, 0, "Batang");   // 0x1005e1fc
    smallFontKorean = CreateFontA(0xc, 0, 0, 0, 0, 0, 0, 0, HANGUL_CHARSET, 0, 0, 0, 0, "Batang");   // 0x1005e200
    smallBoldFontKorean = CreateFontA(0x10, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, HANGUL_CHARSET, 0, 0, 0, 0, "Batang");   // 0x1005e20c
    setFontsByLanguage();
    screen->surface->ReleaseDC(dc);
    cursorImage = surface_load_cached(L"cursor.bmp", 0x10);   // 0x1005e194
    cursorBackground = surface_create(cursorImage->width, cursorImage->height, 0x10);   // 0x1005e180, 0x1005e194
    return screen;
}
