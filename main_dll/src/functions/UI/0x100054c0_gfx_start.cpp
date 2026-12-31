#include "UI.h"

// 0x100054c0 -- starts the interface with DllMain's window and DirectDraw objects: makes screenSurface and clears both of the screen's buffers
UISurface * __cdecl gfx_start(void *window, IDirectDraw *draw, IDirectDrawSurface *primary)
{
    uiWindow = window;   // 0x1005e16c
    uiDirectDraw = draw;   // 0x1005e170
    uiPrimarySurface = primary;   // 0x1005e1ac
    cursorVisible = false;   // 0x1005e174
    screenSurface = gfx_init();   // 0x1005e1b0
    gfx_update();
    surface_fillcolor(screenSurface, 0);   // 0x1005e1b0
    gfx_update();
    surface_fillcolor(screenSurface, 0);   // 0x1005e1b0
    return screenSurface;   // 0x1005e1b0
}
