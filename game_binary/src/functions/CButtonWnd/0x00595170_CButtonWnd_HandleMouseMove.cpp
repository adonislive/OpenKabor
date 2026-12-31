#include "CButtonWnd.h"
// 0x00595170 CButtonWnd::HandleMouseMove: while a mouse button is down on it, SetCheck 0x00595790 by whether the mouse is inside its screen rect

#include "CXWnd.h"


#pragma optimize("t", on)
// 0x00595170 (the real virtual HandleMouseMove, so the vtable slot reaches it)
int CButtonWnd::HandleMouseMove(int x, int y, unsigned int eventInfo)   // 0x00595170
{
    if (MouseButtonState & 3) {
        CXRect r = GetScreenRect(); // 0x005751c0
        unsigned int hi = (*(volatile unsigned int*)&eventInfo) >> 16;
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom && hi != 1) {
            SetCheck(true); // 0x00595790
        } else {
            SetCheck(false); // 0x00595790
        }
    }
    return 0;
}
#pragma optimize("", on)
