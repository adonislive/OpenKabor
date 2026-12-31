// 0x00595670 CButtonWnd::HandleRButtonHeld: the right-button form of HandleLButtonHeld 0x005953e0 (notification 0x17)




#pragma optimize("t", on)
#include "CButtonWnd.h"
int CButtonWnd::HandleRButtonHeld(int mouseX, int mouseY, unsigned int mouseFlags)   // 0x00595670
{
    if (MouseButtonState & 2) {
        CXRect rect = GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&mouseFlags) >> 0x10;
        if (mouseX >= rect.left && mouseX < rect.right &&
            mouseY >= rect.top && mouseY < rect.bottom &&
            flagsHi != 1 &&
            ParentWnd != 0 &&
            IsEnabled != 0)
        {
            CXWnd* p = ParentWnd;
            p->WndNotification(this, 0x17, 0);
        }
    }
    return 0;
}
#pragma optimize("", on)
