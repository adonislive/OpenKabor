#include "Text.h"

// 0x1000b4f0 -- turns an input field into a password field: adds maskedText, which has a * for each character and is shown in place of the text
void __cdecl input_make_password(UIInputField *field)
{
    if (field != 0) {
        field->maskedText = (wchar_t *)malloc(field->size * 2);
        field->maskedText[0] = 0;
    }
}
