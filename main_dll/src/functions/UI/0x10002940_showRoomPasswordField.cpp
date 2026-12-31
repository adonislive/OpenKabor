#include <stdlib.h>
#include <wchar.h>
#include "UI.h"
#include "TextStyles.h"

// 0x10002940 -- shows the password's field in the dialog for a new chat room, and puts the focus on it
void __cdecl showRoomPasswordField()
{
    surface_blit(screenSurface, 0xad, 0x90, passwordFieldImage, 0, 0, passwordFieldImage->width,   // 0x1005e1b0, 0x1005e120
                 passwordFieldImage->height, 0);   // 0x1005e120
    text_draw(screenSurface, 0xb3, 0x82, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_TAB_CHANNELPASS], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    roomPasswordField = input_create(screenSurface, 0xb2, 0x92, 0x118, 0x10, 0x11, 0, TEXTSIZE_NORMAL, TEXTCOLOR_LAVENDER, 0);   // 0x1005e128, 0x1005e1b0
    input_make_password(roomPasswordField);   // 0x1005e128
    input_focus(roomPasswordField);   // 0x1005e128
}
