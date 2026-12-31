#include "CXWndDrawTemplate.h"
// 0x00575060 CXWnd::GetCloseBoxTemplate (MMOBugs GetCloseBoxTemplate() const): with title bar + close box (style 0x0C),
// the close-box template DrawTemplate +0x190 (the one DrawCloseBox 0x005726b0 draws)
#include "CXWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

const CButtonDrawTemplate* CXWnd::GetCloseBoxTemplate() const   // 0x00575060
{
    if ((WindowStyleFlags & 0x0c) == 0x0c && DrawTemplate != 0)
        return &DrawTemplate->CloseBox;
    return 0;
}
