#include "CSliderWnd.h"
// 0x005a7380 CSliderWnd::HandleMouseMove (Mac, MMOBUGS EQClasses.h:4075 HandleMouseMove(CXPoint, unsigned int)): marks the mouse over the thumb
// (GetThumbRect 0x005a6f00); while the thumb is held, moves it to the mouse (SetThumbToOffset 0x005a6fb0,
// from GetMiddleRangeRect 0x005a6d90's left); 0
#pragma optimize("t", on)



int CSliderWnd::HandleMouseMove(int x, int y, unsigned int flags)
{
    CXRect rect;
    Clicked = 0;
    CXRect* r = &GetThumbRect(); // 0x005a6f00

    if (x >= r->left && x < r->right && y >= r->top && y < r->bottom) {
        Clicked = 1;
    }

    if (Held != 0) {
        Clicked = 1;
        CXRect* r2 = &GetMiddleRangeRect();   // 0x005a6d90
        SetThumbToOffset(x - r2->left); // 0x005a6fb0
    }
    return 0;
}
#pragma optimize("", on)
