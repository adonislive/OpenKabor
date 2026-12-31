#include "CEditWnd.h"
// 0x005a3740 CEditWnd::HandleLButtonUp (Mac, MMOBUGS)
// releases the mouse: the window manager's ActiveWndCount down by one, its ActiveWnd cleared at zero

#pragma optimize("y", off)
#pragma optimize("t", on)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer



int CEditWnd::HandleLButtonUp(int x, int y, unsigned int flags)   // 0x005a3740
{
    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    if (mgr->ActiveWnd != this) return 0;
    mgr->ActiveWndCount = mgr->ActiveWndCount - 1;
    if (mgr->ActiveWndCount > 0) return 0;
    mgr->ActiveWnd = 0;
    return 0;
}

#include "CTabWnd.h"
int CTabWnd::HandleLButtonUp(int x, int y, unsigned int flags)   // CTabWnd vtable 0x005eae00 slot 14 = 0x005a3740: the same code (the mouse-down release), folded (compiler_generated.txt fold line)
{
    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    if (mgr->ActiveWnd != this) return 0;
    mgr->ActiveWndCount = mgr->ActiveWndCount - 1;
    if (mgr->ActiveWndCount > 0) return 0;
    mgr->ActiveWnd = 0;
    return 0;
}
