#include "Text.h"

// 0x1000c760 -- adds text to a text box as it is, with color codes shown as text, and doesn't draw it
void __cdecl textbox_add_plain_text(UITextBox *box, const wchar_t *text)
{
    textbox_add_text(box, text, TEXTADD_NO_DRAW | TEXTADD_NO_COLORS);
}
