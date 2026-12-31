#include "CSpellGemWnd.h"
// 0x005a6660 CSpellGemWnd::HandleLButtonUpAfterHeld (Mac, MMOBUGS): the left release after a hold (StoredColor bit 0): message
// 0x18 to the parent when inside (WndNotification, slot 33, CXWnd's 0x00575470), the mouse released

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"



#pragma optimize("t", on)
int CSpellGemWnd::HandleLButtonUpAfterHeld(int x, int y, unsigned int flags)   // 0x005a6660
{
    if (StoredColor & 1) {
        CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 0x10;
        if (x >= rect.left && x < rect.right &&
            y >= rect.top && y < rect.bottom &&
            flagsHi != 1 &&
            ParentWnd != 0)
        {
            CXWnd* p = ParentWnd;
            p->WndNotification(this, 0x18, 0);
        }
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd == this) {
            if (--mgr->ActiveWndCount <= 0)
                mgr->ActiveWnd = 0;
        }
        StoredColor &= ~1;
    }
    return 0;
}
#pragma optimize("", on)
