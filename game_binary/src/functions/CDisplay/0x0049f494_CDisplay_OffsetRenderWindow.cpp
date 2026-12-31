extern int g_0x007986ac; // best guess: g_screenResolutionMode

// 0x0049f494 CDisplay_OffsetRenderWindow

#include "CDisplay.h"
#include "EQMisc.h"   // g_bNewUI
#include "EQGfx_Dx8.h"   // t3dSetCameraRenderWindow
extern "C" unsigned char g_0x008092d8;


// 0x0049f494
void CDisplay::OffsetRenderWindow()
{
    if (g_bNewUI != 0)
        return;

    int mode = g_0x007986ac;
    int yVal;

    if (mode == 0) {
        RenderWindowLeft = (int)g_viewport_left;
        RenderWindowTop = (int)g_viewport_top;   // 0x0079854a
        RenderWindowRight = (int)g_viewport_right;
        yVal = (int)g_viewport_bottom;   // 0x0079854e
        goto store_y;
    }
    if (mode == 1) {
        RenderWindowLeft = (int)g_viewport_left + 0x50;
        RenderWindowTop = (int)g_viewport_top + 0x3c;   // 0x0079854a
        RenderWindowRight = (int)g_viewport_right + 0x50;
        yVal = (int)g_viewport_bottom + 0x3c;   // 0x0079854e
store_y:
        RenderWindowBottom = yVal;
        goto do_call;
    }
    if (mode == 2) {
        int xOff = 0xc0;
        RenderWindowLeft = (int)g_viewport_left + xOff;
        int yOff = 0x90;
        int vpY1 = (int)g_viewport_top;   // 0x0079854a
        vpY1 += yOff;
        RenderWindowTop = vpY1;
        vpY1 = (int)g_viewport_right;
        vpY1 += xOff;
        RenderWindowRight = vpY1;
        xOff = (int)g_viewport_bottom;   // 0x0079854e
        xOff += yOff;
        RenderWindowBottom = xOff;
    } else if (mode == 3) {
        int xOff = 0x140;
        RenderWindowLeft = (int)g_viewport_left + xOff;
        int yOff = 0x110;
        int vpY1 = (int)g_viewport_top;   // 0x0079854a
        vpY1 += yOff;
        RenderWindowTop = vpY1;
        vpY1 = (int)g_viewport_right;
        vpY1 += xOff;
        RenderWindowRight = vpY1;
        xOff = (int)g_viewport_bottom;   // 0x0079854e
        xOff += yOff;
        RenderWindowBottom = xOff;
    } else if (mode == 4) {
        int xOff = 0x1e0;
        RenderWindowLeft = (int)g_viewport_left + xOff;
        int yOff = 0x168;
        int vpY1 = (int)g_viewport_top;   // 0x0079854a
        vpY1 += yOff;
        RenderWindowTop = vpY1;
        vpY1 = (int)g_viewport_right;
        vpY1 += xOff;
        RenderWindowRight = vpY1;
        xOff = (int)g_viewport_bottom;   // 0x0079854e
        xOff += yOff;
        RenderWindowBottom = xOff;
    } else {
        return;
    }
do_call:
    t3dSetCameraRenderWindow(Camera, &RenderWindowLeft);   // 0x007f9ae8
}
