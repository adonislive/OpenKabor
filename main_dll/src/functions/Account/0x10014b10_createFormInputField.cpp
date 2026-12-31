#include "Account.h"

// 0x10014b10 -- does what 0x10014a90 does, for a whole line of a form: the label at its left edge, the input field 0x14a wide
void __cdecl createFormInputField(int x, int y, const wchar_t *label, UIInputField **field, int size, const wchar_t *text)
{
    createLabeledInputField(0x37, y, x, y, 0x14a, label, field, size, text);
}
