#include "EQMisc.h"   // g_ScreenMode
#include "dinput.h"   // DIMOUSESTATE
extern "C" DIMOUSESTATE g_0x008090a8;   // g_DI8MouseState; mouse_client_x / y_dinput_state are its lX / lY
extern int g_0x008092e8; // mouseX2
extern int g_0x008092ec; // mouseY2

// 0x0055b722 centerMouseInViewport
// __cdecl, no params, no return value
// No frame pointer, no callee saves

extern "C" short g_0x00798580;   // cursorX

// 0x0055b722 centerMouseInViewport
void __cdecl centerMouseInViewport()   // 0x0055b722
{
    int centerX;
    int centerY;
    if (g_ScreenMode == 1) {
        centerX = ((int)g_viewport_left + (int)g_viewport_right) / 2;
        mouse_client_x_dinput_state = centerX;   // 0x008090a8
        mouse_client_x_dinput_accum = centerX;   // 0x008092e8
        centerY = ((int)g_viewport_top + (int)g_viewport_bottom) / 2;   // 0x0079854e
    } else {
        centerX = g_mouse_screen_res_x / 2;
        mouse_client_x_dinput_state = centerX;   // 0x008090a8
        mouse_client_x_dinput_accum = centerX;   // 0x008092e8
        centerY = g_mouse_screen_res_y / 2;
    }
    mouse_client_x = (short)centerX;   // 0x00798580
    mouse_client_y_dinput_state = centerY;   // 0x008090ac
    mouse_client_y_dinput_accum = centerY;   // 0x008092ec
    mouse_client_y = (short)centerY;   // 0x00798582
}
