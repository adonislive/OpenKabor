#include "Expansion.h"

// 0x1002b390 -- shows the start picture with text and "Please wait", while the client connects to the chat server or to the login server. The two
// buttons only draw the lines about Sony's rights at the bottom and are destroyed at once
void __cdecl showWaitScreen(const wchar_t *text)
{
    surface_background(screenSurface, L"EQLstart.bmp", 0x10);   // 0x1005e1b0
    UIButton *line1 = button_create(screenSurface, 0, 0x1bd, 0, L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp");   // 0x1005e1b0
    UIButton *line2 = button_create(screenSurface, 0, 0x1cb, 0, L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp");   // 0x1005e1b0
    button_text(line1, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_OVERALY1], 0xe, 0);   // 0x1007ff60
    button_text(line2, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_OVERLAY2], 0xe, 0);   // 0x1007ff60
    text_draw_centered(screenSurface, 0x140, 0xf0, TEXTCOLOR_YELLOW, text, TEXTSIZE_BOLD, FW_SEMIBOLD);   // 0x1005e1b0
    text_draw_centered(screenSurface, 0x140, 0x104, TEXTCOLOR_YELLOW, eqText.strings[PLEASE_WAIT], TEXTSIZE_BOLD, FW_SEMIBOLD);   // 0x1005e1b0, 0x1007ff60
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    button_destroy(line1);
    button_destroy(line2);
}
