#include "Text.h"

// 0x1000bfc0 -- moves a text box on by one line and draws it
void __cdecl textbox_scroll_line(UITextBox *box)
{
    box->firstShown = box->firstShown->next;
    textbox_draw(box);
}
