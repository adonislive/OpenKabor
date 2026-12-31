
// 0x0044bd1e EQ_DragItem_CalcRedraw2
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern int g_0x008092e8;
extern int g_0x008092ec;
#include "EQ_DragItem.h"
#include "EQMisc.h"   // g_ScreenMode
void EQ_DragItem::CalcRedraw2()   // 0x0044bd1e
{
    int x = mouse_client_x_dinput_accum;   // 0x008092e8
    int y = mouse_client_y_dinput_accum;   // 0x008092ec
    if(x < 0) x = 0;
    if(y < 0) y = 0;
    int maxY;
    if(g_ScreenMode == 2) {
        int mx = g_mouse_screen_res_x - 12;
        if(x > mx) x = mx;
        maxY = g_mouse_screen_res_y - 21;
    } else {
        if(x > 628) x = 628;
        maxY = 459;
    }
    if(y > maxY) y = maxY;
    int bottom = y + 0x15;
    int right = x + 0x0C;
    SetRect(DestRect, x, y, right, bottom); // 0x005e32b0
    SetRect(CursorRect, x, y, right, bottom); // 0x005e32b0
}
