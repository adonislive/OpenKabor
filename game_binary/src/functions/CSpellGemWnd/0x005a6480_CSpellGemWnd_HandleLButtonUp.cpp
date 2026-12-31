#include "CSpellGemWnd.h"
// 0x005a6480 CSpellGemWnd::HandleLButtonUp (Mac, MMOBUGS): after a left press (StoredColor bit 0): unchecks the gem (SetCheck
// 0x005a6960), sends the parent message 1 when released inside (WndNotification, slot 33, CXWnd's 0x00575470), releases the mouse

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"



#pragma optimize("t", on)
int CSpellGemWnd::HandleLButtonUp(int x, int y, unsigned int flags)   // 0x005a6480
{
    if (StoredColor & 1) {
        CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 0x10;
        SetCheck(0);   // 0x005a6960
        if (x >= rect.left && x < rect.right &&
            y >= rect.top && y < rect.bottom &&
            flagsHi != 1 &&
            ParentWnd != 0)
        {
            CXWnd* p = ParentWnd;
            p->WndNotification(this, 1, 0)   /* slot 33 */;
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
