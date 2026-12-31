#include "CListWnd.h"
#pragma optimize("t", on)


// 0x0057be40 CListWnd::OnHeaderClick (MMOBUGS, Mac OnHeaderClick(CXPoint); slot 63): finds the column under the point (shifted by
// HScrollPos) and tells the parent (WndNotification, slot 33, CXWnd's 0x00575470; message 14, the column); 0, -1 if the parent fails
struct CXRect_be40 { int left, top, right, bottom; };
struct CXPoint { int x, y; };




// 0x0057be40
int CListWnd::OnHeaderClick(CXPoint pt)
{
    CXRect_be40 rect[2];
    // Left on purpose (measured): GetClientRect (vtable slot 54, +0xD8) is called with &rect[0] as its hidden result
    // pointer, as eqgame does, so the member-pointer call reads the slot. Written `*(CXRect*)&rect[0] = GetClientRect();` the
    // result goes through a temporary and is copied (frame 0x20 -> 0x30, 176 -> 192 B); `CXRect r = GetClientRect();` would need
    // the two pinned references below rewritten, which the no-pin guard refuses.
    (this->*(*(CXRect* (CXWnd::**)(CXRect*) const)(*(char**)this + 0xd8)))((CXRect*)&rect[0]);   // slot 54
    volatile int& vtop = rect[0].top;
    volatile int& vy = pt.y;
    int left = (rect[0].left ? rect[0].left : rect[0].left) + 1;
    int f4v = HScrollPos;
    rect[1].right = rect[0].right;
    pt.x = f4v + pt.x;

    for (int i = 0; ; i++) {
        if (i >= (Columns.count < 1 ? 1 : Columns.count)) return 0;
        int w = GetColumnWidth(i) + left;
        int top, cy;
        if (pt.x >= left && pt.x < w &&
            (top = vtop, cy = vy, cy) >= top &&
            cy < rect[0].bottom &&
            ParentWnd != 0) {
            if (ParentWnd->WndNotification(this, 14, (void*)i) < 0) {
                return -1;
            }
        }
        left = w;
    }
}
