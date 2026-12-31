#include "CSpellGemWnd.h"
// 0x005a6700 CSpellGemWnd::HandleRButtonDown (Mac, MMOBUGS): a right press: StoredColor bit 1, the mouse taken, and message 5
// to the parent (WndNotification, slot 33, CXWnd's 0x00575470)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer




#pragma optimize("t", on)
int CSpellGemWnd::HandleRButtonDown(int x, int y, unsigned int flags)   // 0x005a6700
{
    int result = -1;
    CXRect rect = GetScreenRect(); // 0x005751c0
    unsigned int flagsHi = flags >> 0x10;
    StoredColor |= 2;
    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    if (mgr->ActiveWnd != this)
        mgr->ActiveWndCount = 1;
    else
        mgr->ActiveWndCount += 1;
    mgr->ActiveWnd = this;
    if (x >= rect.left && x < rect.right &&
        y >= rect.top && y < rect.bottom &&
        flagsHi != 1 &&
        ParentWnd != 0 &&
        (flags & 0x10) != 0)
    {
        CXWnd* p = ParentWnd;
        if (p->WndNotification(this, 5, 0) < 0)
            goto done;
    }
    result = 0;
done:
    return result;
}
#pragma optimize("", on)
