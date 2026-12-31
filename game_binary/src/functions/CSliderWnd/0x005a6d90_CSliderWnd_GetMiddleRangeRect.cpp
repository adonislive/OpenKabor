#include "CSliderWnd.h"
#include "CTextureAnimation.h"   // the background's Size
// 0x005a6d90 CSliderWnd::GetMiddleRangeRect (Mac, MMOBUGS EQClasses.h:4063 CXRect GetMiddleRangeRect() const; our earlier name: GetSliderBounds): the
// span between the end caps (GetEndCapLeftRect 0x005a6e20, GetEndCapRightRect 0x005a6e90), the background's height, centred
// (CenterOffset)
#pragma optimize("t", on)
CXRect CSliderWnd::GetMiddleRangeRect() const   // 0x005a6d90 (a by-value rect in eqgame: the hidden out-pointer)
{
    CXRect clientRect = GetClientRect();
    {
        CXSize sz = Background->Size;
        clientRect.bottom = clientRect.top + sz.cy;
    }
    {
        clientRect.left = GetEndCapLeftRect().right;   // 0x005a6e20
    }
    CXRect* slider;
    {
        slider = &GetEndCapRightRect();   // 0x005a6e90
    }
    int off = CenterOffset;
    clientRect.right = slider->left;
    clientRect.top = clientRect.top + off;
    clientRect.bottom = clientRect.bottom + off;
        return clientRect;
}
#pragma optimize("", on)
