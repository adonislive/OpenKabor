#include "Text.h"

// 0x1000b6e0 -- empties an input field, but not its maskedText
void __cdecl input_clear(UIInputField *field)
{
    field->text[0] = 0;
    field->cursor = 0;
    element_draw(field);
}
