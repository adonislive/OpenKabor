#include "ServerList.h"
#include "TextStyles.h"

// 0x10026c40 -- empties the line for messages under the servers
void __cdecl clearServerMessage()
{
    button_destroy(serverMessageLine);   // 0x101e6d10
    surface_blit(screenSurface, 0x74, 0x16a, serverMessageBackground, 0, 0, 0x17c, 0x14, 0);   // 0x1005e1b0, 0x101e6e1c
    serverMessageLine = button_create(screenSurface, 0xf0, 0x168, 0, L"selserver_overlay.bmp", L"selserver_overlay.bmp",   // 0x101e6d10, 0x1005e1b0
        L"selserver_overlay.bmp");
    button_text(serverMessageLine, TEXTCOLOR_LAVENDER, emptyWideText, TEXTSIZE_NORMAL, 0);   // 0x101e6d10, 0x1005e12c
}
