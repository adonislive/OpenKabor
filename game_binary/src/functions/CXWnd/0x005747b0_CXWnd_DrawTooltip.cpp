// 0x005747b0 CXWnd::DrawTooltip -- Zeal's vtable slot 9 (MMOBUGS, Mac / PPC DrawTooltip(const CXWnd*) const): unless the keyboard flags
// have bit 2, the parent draws it, else the tooltip of wnd at the mouse position. Was the stand-in stub_htd::g_0x005747b0.
#include "CXWndManager.h"
#include "CXPoint.h"
#pragma optimize("t", on)


extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

int CXWnd::DrawTooltip(const CXWnd* param) const   // 0x005747b0
{
    unsigned int flags = g_pCXWndManager->GetKeyboardFlags(); // 0x00809db4; 0x0059e6f0
    if ((((char)(flags >> 2)) & 1) == 0) {
        CXWnd* child = ParentWnd;
        if (child) {
            return child->DrawTooltip(param);
        }
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        param->DrawTooltipAtPoint(mgr->AbsMouse); // 0x00574800
    }
    return 0;
}
#pragma optimize("", on)
