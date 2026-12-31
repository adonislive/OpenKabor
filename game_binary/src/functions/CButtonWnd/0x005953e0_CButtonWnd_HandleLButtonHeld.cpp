// 0x005953e0 CButtonWnd::HandleLButtonHeld: while the left button is down on it, notifies the parent (0x16) when the mouse is inside
// it and the button is enabled
#include "CXWnd.h"



#include "CButtonWnd.h"

#pragma optimize("t", on)
// 0x005953e0 (the real virtual, so the vtable slot reaches it)
int CButtonWnd::HandleLButtonHeld(int mouseX, int mouseY, unsigned int mouseFlags)   // 0x005953e0
{
    if (MouseButtonState & 1) {
        CXRect rect = GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&mouseFlags) >> 0x10;
        if (mouseX >= rect.left && mouseX < rect.right &&
            mouseY >= rect.top && mouseY < rect.bottom &&
            flagsHi != 1 &&
            ParentWnd != 0 &&
            IsEnabled != 0)
        {
            CXWnd* p = ParentWnd;
            p->WndNotification(this, 0x16, 0);
        }
    }
    return 0;
}
#pragma optimize("", on)
