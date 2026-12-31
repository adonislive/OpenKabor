#include "CBuffWindow.h"
#include "CXSize.h"
// 0x00409575 CBuffWindow_GetMinSize
// CXSize CBuffWindow::GetMinSize() const  -- returns CXSize by value

#include "CXWnd.h"
#include "CXWndDrawTemplate.h"


// 0x00409575 (the real virtual in CXWnd's out-pointer form, so the vtable slot reaches it)
CXSize* CBuffWindow::GetMinSize(CXSize* out) const   // 0x00409575
{
    const CBuffWindow* const self = this;
    CXSize minSize;
    CXWnd::GetMinSize((CXSize*)(&minSize)); // 0x00573d50 (the CXWnd member, called directly)
    int childWindowPtr = (int)self->Buff[0];
    if (childWindowPtr == 0) {
        *out = minSize;
        return out;
    }
    minSize.cx = (((CXWnd*)childWindowPtr)->Location.right - ((CXWnd*)childWindowPtr)->Location.left) + 1;
    minSize.cy = minSize.cy + (((CXWnd*)childWindowPtr)->Location.bottom - ((CXWnd*)childWindowPtr)->Location.top);
    const CTAFrameDraw* bf = GetBorderFrame(); // 0x00575020
    if (bf != 0) {
        CXSize inner = bf->GetFrameSize();   // 0x0040979c
        minSize.cx = minSize.cx + inner.cx;
    }
    if (((unsigned char)self->WindowStyleFlags & 1) != 0) {
        CXWndDrawTemplate* btn = self->DrawTemplate;
        if (btn != 0) {
            minSize.cx = minSize.cx + btn->VScrollbar.UpButton.GetSize().cx;
        }
    }
    *out = minSize;
    return out;
}
