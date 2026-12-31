#include "CSpellGemWnd.h"
// 0x005a68c0 CSpellGemWnd::HandleRButtonUpAfterHeld (Mac, MMOBUGS): the right release after a hold (StoredColor bit 1): message
// 0x19 to the parent when inside (WndNotification, slot 33, CXWnd's 0x00575470), the mouse released

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"



#pragma optimize("t", on)
int CSpellGemWnd::HandleRButtonUpAfterHeld(int x, int y, unsigned int flags)   // 0x005a68c0
{
    if (StoredColor & 2) {
        CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 0x10;
        if (x >= rect.left && x < rect.right &&
            y >= rect.top && y < rect.bottom &&
            flagsHi != 1 &&
            ParentWnd != 0)
        {
            CXWnd* p = ParentWnd;
            p->WndNotification(this, 0x19, 0);
        }
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd == this) {
            if (--mgr->ActiveWndCount <= 0)
                mgr->ActiveWnd = 0;
        }
        StoredColor &= ~2;
    }
    return 0;
}
#pragma optimize("", on)
