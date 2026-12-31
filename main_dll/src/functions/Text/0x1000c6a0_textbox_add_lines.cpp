#include "Text.h"

// 0x1000c6a0 -- adds text to a text box, line by line, and draws the box. Mistake of the DLL: it writes a 0 over the \n after each line with text, in the
// caller's own text, so the same text ends there when it is passed again. 0x100188c0 does that with two texts of eqText
void __cdecl textbox_add_lines(UITextBox *box, const wchar_t *text)
{
    wchar_t *end;
    wchar_t *next;

    while (text != 0) {
        while (*text == L'\n') {
            textbox_add_empty_line(box);
            text++;
        }
        end = wcschr(text, L'\n');
        if (end != 0) {
            next = end + 1;
            *end = 0;
        } else {
            next = 0;
        }
        textbox_add_text(box, text, TEXTADD_NO_DRAW);
        text = next;
    }
    textbox_draw(box);
}
