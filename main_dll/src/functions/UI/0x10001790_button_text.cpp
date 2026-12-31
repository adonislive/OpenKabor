#include <wchar.h>
#include "UI.h"

// 0x10001790 button_text (the DLL's own name, from its error text) -- writes text on all pictures of a button, in the middle, and draws the button
void __cdecl button_text(UIButton *button, int color, const wchar_t *text, int font, int weight)
{
    HDC dc;
    SIZE size;
    int x, y;

    if (text != 0) {
        button->images[0]->surface->GetDC(&dc);
        SetTextAlign(dc, 0);
        font_select(dc, font, weight);
        if (GetTextExtentPoint32W(dc, text, wcslen(text), &size) == 0) {
            showErrorMessageAndExit(eqText.strings[ERROR_GetTextExtentPoint32_FAILED], GetLastError());   // 0x1007ff60
            return;
        }
        button->images[0]->surface->ReleaseDC(dc);
        x = button->images[0]->width / 2 - size.cx / 2;
        y = button->images[0]->height / 2 - size.cy / 2;
        if (button->images[0] != 0)
            text_draw(button->images[0], x, y, color, text, font, weight);
        if (button->images[1] != 0)
            text_draw(button->images[1], x, y, color, text, font, weight);
        if (button->images[2] != 0)
            text_draw(button->images[2], x, y, color, text, font, weight);
        element_draw(button);
    }
}
