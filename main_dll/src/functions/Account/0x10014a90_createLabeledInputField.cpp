#include "Account.h"

// 0x10014a90 -- a label and an input field with room for size characters, of which size - 2 can be typed; text is what stands in it at first, 0 for
// nothing
void __cdecl createLabeledInputField(int labelX, int labelY, int x, int y, int width, const wchar_t *label, UIInputField **field, int size,
    const wchar_t *text)
{
    text_draw(screenSurface, labelX, labelY, TEXTCOLOR_DARK_BROWN, label, TEXTSIZE_NORMAL, 0);   // 0x1005e1b0
    input_draw_frame(x, y, width);
    *field = input_create(screenSurface, x + 2, y, width, 0x10, size, 0, TEXTSIZE_NORMAL, TEXTCOLOR_LIGHT_BROWN, 0);   // 0x1005e1b0
    if (text != 0)
        input_insert(*field, text, true);
}
