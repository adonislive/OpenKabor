#include <stdlib.h>
#include "UI.h"

// 0x100018d0 checkbox_create (the DLL's own name, from its error text) -- makes a checkbox and draws it. text is its label on the right, 0 for
// none; a click on the label counts too
UICheckbox * __cdecl checkbox_create(UISurface *parent, int x, int y, const wchar_t *uncheckedImage, const wchar_t *checkedImage, int checked,
                                   int color, const wchar_t *text, int font, int weight)
{
    UICheckbox *checkbox;
    int width, height;
    int textWidth = 0;

    if (parent == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_CHECK_TO_NULL]);   // 0x1007ff60
        return 0;
    }
    checkbox = (UICheckbox *)malloc(sizeof(UICheckbox));
    if (checkbox != 0) {
        checkbox->type = UIELEMENT_CHECKBOX;
        checkbox->parent = parent;
        checkbox->checked = checked;
        checkbox->images[0] = surface_load_cached(uncheckedImage, 0x10);
        checkbox->images[1] = surface_load_cached(checkedImage, 0x10);
        width = checkbox->images[0]->width;
        height = checkbox->images[0]->height;
        if (text != 0)
            textWidth = text_draw(parent, x + width + 8, y, color, text, font, weight) + 8;
        width += textWidth;
        checkbox->textWidth = textWidth;
        checkbox->area.left = x;
        checkbox->area.top = y;
        checkbox->area.right = x + width;
        checkbox->area.bottom = y + height;
        insertLinkedListNodeAfter(&parent->children, 0, checkbox);
        element_draw(checkbox);
    }
    return checkbox;
}
