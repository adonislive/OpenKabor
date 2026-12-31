#include "Text.h"

// 0x1000ae90 -- makes an input field and draws it. Returns 0 without a surface or memory. size is the room for its text, in characters. The first field
// that isn't read only gets the keys. font counts only for a field with one line: above 0 large, below 0 small, 0 normal
UIInputField * __cdecl input_create(UISurface *parent, int x, int y, int width, int height, int size, UISurface *background, int font, int color, int flags)
{
    UIInputField *field;
    RECT to;
    DDBLTFX effects;
    int i;

    if (parent == 0)
        return 0;
    field = (UIInputField *)malloc(sizeof(UIInputField));
    if (field != 0) {
        if (flags & UIINPUT_LINES) {
            field->type = UIELEMENT_INPUT_LINES;
            font = 0;
        } else if (flags & UIINPUT_READONLY) {
            field->type = UIELEMENT_INPUT_READONLY;
            font = 0;
        } else {
            field->type = UIELEMENT_INPUT;
        }
        field->parent = parent;
        field->area.left = x;
        field->area.top = y;
        field->area.right = x + width;
        field->area.bottom = y + height;
        field->cursor = 0;
        field->text = (wchar_t *)malloc(size * 2);
        field->text[0] = 0;
        field->size = size;
        if (background != 0) {
            field->background = background;
            field->borrowedBackground = 1;
        } else {
            field->background = surface_create(width, height, 0x10);
            field->borrowedBackground = 0;
            to.left = 0;
            to.top = 0;
            to.right = width;
            to.bottom = height;
            effects.dwSize = sizeof(effects);
            effects.dwROP = SRCCOPY;
            field->background->surface->Blt(&to, parent->surface, &field->area, DDBLT_ROP | DDBLT_WAIT, &effects);
            if (flags & UIINPUT_DARK)
                surface_darken(field->background);
        }
        field->surface = surface_create(width, height, 0x10);
        field->caretShown = 0;
        field->caretTime = timeGetTime();
        field->maskedText = 0;
        if (font > 0)
            field->font = largeFont;   // 0x1005e1c8
        else if (font < 0)
            field->font = smallFont;   // 0x1005e1c4
        else
            field->font = normalFont;   // 0x1005e1c0
        field->color = color;
        field->flags = flags;
        field->field_44 = 0;
        field->caretLine = 0;
        for (i = 0; i < 0x15; i++)
            field->lineStarts[i] = 0;
        insertLinkedListNodeAfter(&parent->children, 0, field);
        element_draw(field);
        if (focusedField == 0 && !(field->flags & UIINPUT_READONLY)) {   // 0x1005e1bc
            field->caretShown = 1;
            focusedField = field;   // 0x1005e1bc
        }
    }
    return field;
}
