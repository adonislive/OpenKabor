#include <stdlib.h>
#include "UI.h"

// 0x10001530 button_create (the DLL's own name, from its error text) -- makes a button from three pictures, one for each
// UIBUTTON_ state, and draws it. flags are UIPLACE_ words
UIButton * __cdecl button_create(UISurface *parent, int x, int y, int flags, const wchar_t *normalImage, const wchar_t *pressedImage, const wchar_t *hotImage)
{
    UIButton *button;
    int width, height;

    if (parent == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_BUTTON_TO_NULL]);   // 0x1007ff60
        return 0;
    }
    button = (UIButton *)malloc(sizeof(UIButton));
    if (button != 0) {
        button->type = UIELEMENT_BUTTON;
        button->parent = parent;
        button->state = UIBUTTON_NORMAL;
        button->images[0] = surface_load_cached(normalImage, 0x10);
        button->images[1] = surface_load_cached(pressedImage, 0x10);
        button->images[2] = surface_load_cached(hotImage, 0x10);
        width = button->images[0]->width;
        height = button->images[0]->height;
        if (flags & UIPLACE_CENTER_X)
            x = 0x140 - width / 2;
        if (flags & UIPLACE_CENTER_Y)
            y = 0xf0 - height / 2;
        if (flags & UIPLACE_BOTTOM) {
            if (y == 0)
                y = 0x1e0;
            y = y - 10 - height;
        }
        if (flags & UIPLACE_INDENT)
            x += 10;
        if (flags & UIPLACE_RIGHT) {
            if (x == 0)
                x = 0x280;
            x = x - 10 - width;
        }
        button->area.top = y;
        button->area.left = x;
        button->area.right = x + width;
        button->area.bottom = y + height;
        insertLinkedListNodeAfter(&parent->children, 0, button);
        element_draw(button);
    }
    return button;
}
