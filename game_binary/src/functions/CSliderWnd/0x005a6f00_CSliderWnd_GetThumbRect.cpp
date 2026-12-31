#include "CSliderWnd.h"

// 0x005a6f00 CSliderWnd::GetThumbRect (MMOBUGS EQClasses.h:4064 CXRect GetThumbRect() const; our earlier name: GetSliderRect): the thumb button's size
// (CButtonDrawTemplate::GetSize 0x00570e00) in the middle range (GetMiddleRangeRect 0x005a6d90), ThumbPos from its left
#pragma optimize("t", on)

#include "CXSize.h"   // CButtonDrawTemplate::GetSize 0x00570e00's result



CXRect CSliderWnd::GetThumbRect() const   // 0x005a6f00
{
    CXRect bounds = GetMiddleRangeRect();   // 0x005a6d90
    bounds.bottom = bounds.top + Thumb.GetSize().cy;   // 0x00570e00
    bounds.left = bounds.left + ThumbPos;
    bounds.right = bounds.left + Thumb.GetSize().cx;   // 0x00570e00
        return bounds;
}
