#include "Text.h"

// 0x1000b580 -- puts text in at the caret. Does nothing when it doesn't fit. maskedText doesn't get the new characters
void __cdecl input_insert(UIInputField *field, const wchar_t *text, bool redraw)
{
    int length;
    int oldLength;
    int end;
    int i;

    if (field != 0 && text != 0) {
        length = wcslen(text);
        oldLength = wcslen(field->text);
        if (length != 0 && oldLength + length + 1 < field->size) {
            for (i = oldLength - 1; i >= field->cursor; i--)
                field->text[i + length] = field->text[i];
            end = oldLength + length;
            for (i = 0; i < length; i++) {
                field->text[field->cursor] = text[i];
                field->cursor++;
            }
            if (field->cursor > end)
                end = field->cursor;
            field->text[end] = 0;
            if (redraw)
                element_draw(field);
        }
    }
}
