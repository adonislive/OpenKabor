#include <stdlib.h>
#include <wchar.h>
#include "UI.h"

// 0x100029e0 -- takes the password's field away again
void __cdecl hideRoomPasswordField()
{
    input_focus(roomNameField);   // 0x1005e118
    surface_blit(screenSurface, 0xad, 0x80, passwordFieldBackground, 0, 0, passwordFieldBackground->width,   // 0x1005e1b0, 0x1005e124
                 passwordFieldBackground->height, 0);   // 0x1005e124
    if (roomPasswordField != 0) {   // 0x1005e128
        input_destroy(roomPasswordField);   // 0x1005e128
        roomPasswordField = 0;   // 0x1005e128
    }
}
