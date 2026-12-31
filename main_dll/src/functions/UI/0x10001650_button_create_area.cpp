#include <stdlib.h>
#include "UI.h"

// 0x10001650 button_create_area (our name, after button_create, whose error text it shows) -- makes a button without pictures: only an area
// to click. The credits use it for the whole screen
UIButton * __cdecl button_create_area(UISurface *parent, int x, int y, int width, int height)
{
    UIButton *button;

    if (parent == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_BUTTON_TO_NULL]);   // 0x1007ff60
        return 0;
    }
    button = (UIButton *)malloc(sizeof(UIButton));
    if (button != 0) {
        button->type = UIELEMENT_BUTTON;
        button->parent = parent;
        button->state = UIBUTTON_NORMAL;
        button->images[0] = 0;
        button->images[1] = 0;
        button->images[2] = 0;
        button->area.left = x;
        button->area.top = y;
        button->area.right = x + width;
        button->area.bottom = y + height;
        insertLinkedListNodeAfter(&parent->children, 0, button);
        element_draw(button);
    }
    return button;
}
