#include "CXWndDrawTemplate.h"
// 0x00575080 CXWnd::GetMinimizeBoxTemplate (MMOBugs GetMinimizeBoxTemplate() const): with title bar + minimize box
// (style 0x24), the minimize-box template DrawTemplate +0x1bc (the one DrawMinimizeBox 0x005727b0 draws)
#include "CXWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

const CButtonDrawTemplate* CXWnd::GetMinimizeBoxTemplate() const   // 0x00575080
{
    if ((WindowStyleFlags & 0x24) == 0x24 && DrawTemplate != 0)
        return &DrawTemplate->MinimizeBox;
    return 0;
}
