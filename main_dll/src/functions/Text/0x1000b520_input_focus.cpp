#include "Text.h"

// 0x1000b520 -- lets an input field have the keys and the caret; not one that is read only
void __cdecl input_focus(UIInputField *field)
{
    if (field != 0 && focusedField != field && !(field->flags & UIINPUT_READONLY)) {   // 0x1005e1bc
        if (focusedField != 0) {   // 0x1005e1bc
            focusedField->caretShown = 0;   // 0x1005e1bc
            element_draw(focusedField);   // 0x1005e1bc
        }
        field->caretShown = 1;
        field->caretTime = timeGetTime();
        focusedField = field;   // 0x1005e1bc
        element_draw(field);
    }
}
