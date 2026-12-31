#include "CSliderWnd.h"
// 0x005a6d20 CSliderWnd::UpdateMiddleRange (Mac, MMOBUGS EQClasses.h:4085; our earlier name: UpdateSliderDimensions): the range is the middle range's
// width (GetMiddleRangeRect 0x005a6d90), the bars are centred on the background's height (CenterOffset), then the thumb follows
// (UpdateThumb 0x005a6d00)
// Source shape: the background's whole size is read, though only its height is used
#include "CTextureAnimation.h"


#pragma optimize("t", on)
void CSliderWnd::UpdateMiddleRange()   // 0x005a6d20
{
    CXRect bounds = GetMiddleRangeRect();   // 0x005a6d90
    CTextureAnimation* anim = Background;
    Range = bounds.right - bounds.left;
    CXSize sz = anim->Size;
    CenterOffset = (Location.bottom - Location.top - sz.cy) / 2;
    UpdateThumb(); // 0x005a6d00
}
#pragma optimize("", on)
