#include "Text.h"

// 0x1000c690 -- adds an empty line to a text box
void __cdecl textbox_add_empty_line(UITextBox *box)
{
    textbox_add_line(box);
}
