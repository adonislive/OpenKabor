#include "CSliderWnd.h"
#include "CTextureAnimation.h"   // the end cap's Size
// 0x005a6e90 CSliderWnd::GetEndCapRightRect (MMOBUGS EQClasses.h:4062 CXRect GetEndCapRightRect() const; our earlier name: CalculateSliderRect): the
// right end cap's size at the client rect's right, centred (CenterOffset)
// Source shape: the end cap's size is read twice, before and after the bottom store, as eqgame reads it
#pragma optimize("t", on)
CXRect CSliderWnd::GetEndCapRightRect() const   // 0x005a6e90
{
    CXRect rect = GetClientRect();
    CTextureAnimation* td = EndCapRight;
    int clientRight = rect.right;
    int off = CenterOffset;
    CXSize sz1 = td->Size;
    int clientTop = rect.top;
    int botBase = sz1.cy + clientTop;
    rect.bottom = botBase;
    CXSize sz2 = td->Size;
    int newLeft = clientRight - sz2.cx;
    rect.left = newLeft;
    rect.top = rect.top + off;
    rect.bottom = rect.bottom + off;
    rect.right = clientRight;
        return rect;
}
#pragma optimize("", on)
