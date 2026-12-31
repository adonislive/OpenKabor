// 0x0057c440 CListWnd::HandleLButtonUp (Mac, MMOBUGS HandleLButtonUp(CXPoint, unsigned int); slot 14): ends a separator drag (the
// list stops being the window manager's ActiveWnd); a release inside the client rect over PressedLine's row tells the parent
// (WndNotification, slot 33, CXWnd's 0x00575470; message 2, the row). Then PressedLine = -1. 0, -1 if the parent fails.
#include "CListWnd.h"
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer






#pragma optimize("t", on)

// 0x0057c440
int CListWnd::HandleLButtonUp(int x, int y, unsigned int flags)
{
    int result = -1;
    if (DraggingSeparator != -1) {
        DraggingSeparator = -1;
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd == this) {
            if (--mgr->ActiveWndCount <= 0)
                mgr->ActiveWnd = 0;
        }
    }
    {
        CXRect rect = GetClientRect();
        if (!(x >= (rect.left ? rect.left : rect.left) + 1 && x < rect.right && y >= rect.top && y < rect.bottom &&
              PressedLine >= 0 && PressedLine < Lines.count))
            goto done;
    }
    {
        CXRect rect = this->GetItemRect(PressedLine, -1);   // 0x0057bb40
        if (x >= rect.left && x < rect.right && y >= rect.top && y < rect.bottom &&
            ParentWnd != 0) {
            int line = PressedLine;
            if (ParentWnd->WndNotification(this, 2, (void*)line) < 0)
                goto end;
        }
    }
done:
    PressedLine = -1;
    result = 0;
end:
    return result;
}
#pragma optimize("", on)
