#include "CXWndDrawTemplate.h"
// 0x00417bf1 CContextMenu_Activate
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CListWnd.h"
#include "CXSize.h"


#include "CContextMenu.h"
#include "CXWnd.h"
void CContextMenu::Activate(int x, int y, int flipOffset, int zLayer)   // 0x00417bf1
{
    CXRect rect;

    CXSize inner = DrawTemplate->Border.GetFrameSize();   // 0x0040979c

    int sum_y = SeparatorCount * LineHeight + inner.cy + y;
    rect.left = x - 3;
    rect.top = y;
    rect.right = GetColumnWidth(1) + inner.cx + 0x14 + x; // 0x00579090
    rect.bottom = sum_y;

    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    int max_y = mgr->ScreenHeight;
    if (sum_y > max_y) {
        int delta = sum_y - max_y;
        rect.top = y - delta;
        rect.bottom = sum_y - delta;
    }
    int max_x = mgr->ScreenWidth;
    if (rect.right > max_x) {
        if (flipOffset > 0) {
            int adj = (rect.right - rect.left) - 6 + flipOffset;
            rect.left -= adj;
            rect.right -= adj;
        } else {
            int adj = rect.right - max_x;
            rect.left -= adj;
            rect.right -= adj;
        }
    }
    ((CXWnd*)(this))->MoveAndInvalidate(*(CXRect*)&(rect)); // 0x00573600
    ClearAllSel(); // 0x00579cc0
    ((CXWnd*)(this))->SetZLayer(zLayer + 0x3e8); // 0x00575690
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
    ((CXWnd*)(this))->SetFocus(); // 0x00572290
}
