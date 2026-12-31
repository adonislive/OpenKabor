#include "Text.h"

// 0x1000adc0 -- draws text with its middle at x. Returns its width in pixels
int __cdecl text_draw_centered(UISurface *surface, int x, int y, int color, const wchar_t *text, int font, int weight)
{
    HDC dc;
    SIZE size;

    if (text == 0)
        return 0;
    surface->surface->GetDC(&dc);
    SetTextColor(dc, color);
    SetBkMode(dc, TRANSPARENT);
    SetTextAlign(dc, 0);
    font_select(dc, font, weight);
    GetTextExtentPoint32W(dc, text, wcslen(text), &size);
    TextOutW(dc, x - size.cx / 2, y, text, wcslen(text));
    surface->surface->ReleaseDC(dc);
    return size.cx;
}
