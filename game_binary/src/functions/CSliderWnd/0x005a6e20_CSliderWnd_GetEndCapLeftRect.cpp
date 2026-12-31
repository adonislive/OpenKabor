#include "CSliderWnd.h"
#include "CTextureAnimation.h"   // the end cap's Size
// 0x005a6e20 CSliderWnd::GetEndCapLeftRect (MMOBUGS EQClasses.h:4061 CXRect GetEndCapLeftRect() const; our earlier name: GetSliderTextureRect): the left
// end cap's size at the client rect's left, centred (CenterOffset)
// Source shape: the end cap's size is read twice, before and after the bottom store, and the offset last, as eqgame reads them
#pragma optimize("t", on)





CXRect CSliderWnd::GetEndCapLeftRect() const   // 0x005a6e20
{
    CXRect rect = GetClientRect();
    CXSize sz1 = EndCapLeft->Size;
    rect.bottom = sz1.cy + rect.top;
    CXSize sz2 = EndCapLeft->Size;
    rect.right  = sz2.cx + rect.left;
    int offset = CenterOffset;
    rect.top    = rect.top + offset;
    rect.bottom = rect.bottom + offset;
        return rect;
}
#pragma optimize("", on)
