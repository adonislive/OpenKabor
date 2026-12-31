#include "CXWndDrawTemplate.h"
#include "CXSize.h"
#include "CXWnd.h"
#include "CXRect.h"
// 0x00573d50 CXWnd::GetMinSize (Zeal's vtable slot 55, MMOBUGS, Mac GetMinSize() const): the smallest size the frame allows -- the
// border's thickness, the title bar's extent and length with its close / minimize / tile boxes, the vertical scrollbar's button width
// Left on purpose (measured): Mac / MMOBUGS return the size by value; declared so, CEverQuest::DoMainLoop 0x0053df6e
// compiles 3 bytes shorter (0x13c6, not 0x13c9), so the out pointer stays.

#pragma optimize("t", on)


// 0x00573d50
CXSize* CXWnd::GetMinSize(CXSize* out) const   // CXWnd vtable 0x005eaa94 slot 55
{
    CXSize size(0, 0);
    unsigned int flags = WindowStyleFlags;
    const CTAFrameDraw* b = GetBorderFrame(); // 0x00575020
    const CTAFrameDraw* titlebar = GetTitlebarHeader(); // 0x00575040
    if (b) {
        CXRect r = b->GetInnerRect(CXRect(0, 0, 100, 100)); // 0x005a59a0
        CXSize border(r.left - r.right + 100, r.top - r.bottom + 100);
        size.cx = border.cy;
        size.cy = border.cx;
    }
    if ((flags & 4) && titlebar) {
        size.cy += titlebar->GetExtent();
        size.cx += titlebar->GetMinLength();   // 0x005a5930
        if ((flags & 8) && DrawTemplate)
            size.cx += DrawTemplate->CloseBox.GetSize().cx;   // 0x00570e00
        if (flags & 0x20)
            size.cx += DrawTemplate->MinimizeBox.GetSize().cx;   // 0x00570e00
        if (flags & 0x10)
            size.cx += DrawTemplate->TileBox.GetSize().cx;   // 0x00570e00
    }
    if ((flags & 1) && DrawTemplate)
        size.cx += DrawTemplate->VScrollbar.UpButton.GetSize().cx;   // 0x00570e00
    *out = size;
    return out;
}
