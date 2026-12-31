#include "Text.h"
#include <stdarg.h>

// 0x1000c710 -- like printf into a text box; at most 0x14000 characters
void __cdecl textbox_printf(UITextBox *box, const wchar_t *text, ...)
{
    wchar_t formatted[0x14000];
    va_list arguments;

    va_start(arguments, text);
    _vsnwprintf(formatted, 0x14000, text, arguments);
    textbox_add_lines(box, formatted);
}
