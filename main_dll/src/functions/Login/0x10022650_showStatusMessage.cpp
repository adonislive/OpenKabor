#include "Login.h"
#include "TextStyles.h"

// 0x10022650 -- shows "Status:" and a text in the login screens' status line
void __cdecl showStatusMessage(const wchar_t *text)
{
    int width;

    clearStatusMessage();
    width = text_draw(screenSurface, 0x136, 0x190, TEXTCOLOR_BLUE, eqText.strings[SISATEXT_STATUS2], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, width + 0x13e, 0x190, TEXTCOLOR_RED, text, TEXTSIZE_NORMAL, 0);   // 0x1005e1b0
}
