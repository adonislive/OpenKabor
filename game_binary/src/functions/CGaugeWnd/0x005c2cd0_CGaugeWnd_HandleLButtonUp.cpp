#include "CGaugeWnd.h"
// 0x005c2cd0 CGaugeWnd::HandleLButtonUp (Mac, MMOBUGS EQClasses.h:1961): a release inside the window (CXWnd::GetScreenRect 0x005751c0)
// whose high flag word is not 1 tells the game (HandleGaugeLButtonUpInEQ 0x00436474) and notifies the parent window (code 1); returns
// 0, or -1 when the parent's notification fails
// Source shape (measured): the shift named (flagsHi = flags >> 16) and tested twice (flagsHi != 1 && flagsHi != 1); with one test it
// folds into the compare (+6 bytes)

void __cdecl HandleGaugeLButtonUpInEQ(int targetIndex);   // definer's C++ declaration; 0x00436474




#pragma optimize("t", on)
int CGaugeWnd::HandleLButtonUp(int x, int y, unsigned int flags)   // 0x005c2cd0
{
    int result = -1;
    CXRect rect = GetScreenRect(); // 0x005751c0
    unsigned int flagsHi = flags >> 0x10;
    if (x >= rect.left && x < rect.right &&
        y >= rect.top && y < rect.bottom &&
        flagsHi != 1 && flagsHi != 1)
    {
        HandleGaugeLButtonUpInEQ(EQType);   // 0x00436474
        CXWnd* p = ParentWnd;
        if (p != 0 && p->WndNotification(this, 1, &x) < 0)
            goto done;
    }
    result = 0;
done:
    return result;
}
#pragma optimize("", on)
