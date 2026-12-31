#include <stdlib.h>
#include <wchar.h>
#include "UI.h"
#include "TextStyles.h"

// 0x100036e0 -- shows a text without buttons while the server is busy; closeWaitDialog closes it
void __cdecl showWaitDialog(const wchar_t *text)
{
    UISurface *image;

    dialog_push();
    surface_darken(screenSurface);   // 0x1005e1b0
    image = surface_load_cached(L"dialog.bmp", 0x10);
    surface_blit(screenSurface, 0xaa, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    surface_release(image);
    waitText = textbox_create(screenSurface, 0xdc, 0x64, 0xc8, 0x86, 0x14, TEXTCOLOR_DARK_BROWN, normalFont, 0);   // 0x1005e0dc, 0x1005e1b0, 0x1005e1c0
    textbox_add_lines(waitText, text);   // 0x1005e0dc
}
