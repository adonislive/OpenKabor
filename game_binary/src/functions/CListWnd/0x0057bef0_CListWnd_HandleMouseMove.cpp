// 0x0057bef0 CListWnd::HandleMouseMove (Mac, MMOBUGS HandleMouseMove(CXPoint, unsigned int); slot 23): with sizable columns,
// records the separator under the mouse (HoverSeparator; GetSeparatorRect 0x0057c7d0) and, while one is dragged
// (DraggingSeparator), moves it to the mouse while the mouse is in the client rect (ShiftColumnSeparator 0x00579170); 0

#include "CListWnd.h"
#pragma optimize("t", on)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

// 0x0057bef0
int CListWnd::HandleMouseMove(int x, int y, unsigned int flags)   // 0x0057bef0
{
    if (ColumnsSizable) {
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        CXPoint pt = mgr->AbsMouse;
        int n = Columns.count;
        if (n < 1) n = 1;

        HoverSeparator = -1;
        int i = 0;
        if (i < n - 1) {
            while (1) {
                CXRect* r = &GetSeparatorRect(i);
                if (pt.x >= r->left && pt.x < r->right &&
                    pt.y >= r->top && pt.y < r->bottom) {
                    HoverSeparator = i;
                    break;
                }
                i++;
                if (i >= n - 1) break;
            }
        }

        if (DraggingSeparator != -1) {
            {
                CXRect rect = GetClientRect();
                if (!(pt.x >= (rect.left ? rect.left : rect.left) + 1 && pt.x < rect.right && pt.y >= rect.top && pt.y < rect.bottom))
                    return 0;
            }
            {
                CXRect sep = GetSeparatorRect(DraggingSeparator);
                int center = (sep.left + sep.right) / 2;
                ShiftColumnSeparator(DraggingSeparator, pt.x - center);
            }
        }
    }
    return 0;
}

#pragma optimize("", on)
