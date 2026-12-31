#include "Text.h"

// 0x1000bc80 -- frees a text box and its lines. What it showed stays on the screen
void __cdecl textbox_destroy(UITextBox *box)
{
    surface_release(box->background);
    textbox_clear(box);
    free(box);
}
