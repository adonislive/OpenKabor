#include "Text.h"

// 0x1000ab50 -- finds the largest font height, from font downwards, with which the text fits into width and height. Draws nothing
int __cdecl text_fit_font(UISurface *surface, int width, int height, const wchar_t *text, int font, int weight)
{
    HDC dc;
    SIZE size;

    if (text == 0)
        return 0;
    surface->surface->GetDC(&dc);
    for (;;) {
        font_select(dc, font, weight);
        GetTextExtentPoint32W(dc, text, wcslen(text), &size);
        if (width > size.cx && height > size.cy)
            break;
        font--;
    }
    surface->surface->ReleaseDC(dc);
    return font;
}
