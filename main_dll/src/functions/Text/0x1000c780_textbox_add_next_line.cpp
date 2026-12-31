#include "Text.h"

// 0x1000c780 -- adds the text up to the next line break and returns the rest, 0 at the end. Doesn't draw the text. It writes a 0 over the \n. In front of
// the text, two \n count as one empty line, like \r\n
const wchar_t * __cdecl textbox_add_next_line(UITextBox *box, const wchar_t *text)
{
    wchar_t *end;
    wchar_t *next;

    while (*text == L'\n' || *text == L'\r') {
        textbox_add_empty_line(box);
        text++;
        if (*text == L'\n' || *text == L'\r')
            text++;
    }
    end = wcschr(text, L'\n');
    if (end != 0) {
        next = end + 1;
        *end = 0;
    } else {
        next = 0;
    }
    textbox_add_plain_text(box, text);
    return next;
}
