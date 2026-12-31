#include "CDisplay.h"
#include "EQMisc.h"   // the viewport / container aliases
#include "EQGfx_Dx8.h"   // t3dSetCameraRenderWindow

// 0x0049f5d8 CDisplay_ResetRenderWindow
// MMOBUGS names it at the address (eqgame.h:612, CDisplay__ResetRenderWindow; its list EQClasses.cpp:3341); ours was
// UpdateCameraAfterModeSwitch_t3dSetCameraRenderWindow (Mac's UpdateCameraAfterModeSwitch is 0x004acb64, which calls this one).
// It copies the viewport into RenderWindowLeft..Bottom and gives the camera that render window.

// 0x0049f5d8
void CDisplay::ResetRenderWindow() {
    RenderWindowLeft = (int)g_viewport_left;
    RenderWindowTop = (int)g_viewport_top;   // 0x0079854a
    RenderWindowRight = (int)g_viewport_right;
    RenderWindowBottom = (int)g_viewport_bottom;   // 0x0079854e
    t3dSetCameraRenderWindow(Camera, &RenderWindowLeft);   // 0x007f9ae8
}
