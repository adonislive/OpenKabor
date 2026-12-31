#include "CTabWnd.h"
#include "CPageWnd.h"
#include "CXPoint.h"
// 0x00593dc0 CTabWnd::HandleLButtonDown (Mac, MMOBUGS HandleLButtonDown(CXPoint, unsigned int); ours keeps CXWnd's slot form (int,
// int, unsigned int)): the page whose tab holds the point (GetPageFromTabPoint 0x00593f10) is activated by the window manager
// (CXWndManager::ActivateWnd 0x005a0d50) and selected (SetPage 0x00593ad0, notifying the parent); returns 0

#include "CXWndManager.h"


extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer


#pragma optimize("t", on)
int CTabWnd::HandleLButtonDown(int x, int y, unsigned int p2)   // 0x00593dc0
{
    CPageWnd* page = GetPageFromTabPoint(*(CXPoint*)&x); // 0x00593f10 (x and y are the point eqgame passes whole: MMOBUGS HandleLButtonDown(CXPoint, unsigned int); CXWnd's slot keeps them as two ints, CXWnd.h:98; CXPoint(x, y) changes this function's code, measured)
    if (page) {
        (*g_ppCXWndManager)->ActivateWnd(page);  // 0x00809c34; 0x005a0d50
        SetPage(page, 1); // 0x00593ad0
    }
    return 0;
}
#pragma optimize("", on)
