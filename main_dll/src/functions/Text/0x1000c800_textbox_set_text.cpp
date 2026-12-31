#include "Text.h"

// 0x1000c800 -- shows another text in a text box
void __cdecl textbox_set_text(UITextBox *box, const wchar_t *text)
{
    textbox_clear(box);
    textbox_add_lines(box, text);
}
