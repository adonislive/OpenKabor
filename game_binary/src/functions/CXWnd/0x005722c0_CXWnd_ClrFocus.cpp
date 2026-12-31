// 0x005722c0 CXWnd::ClrFocus -- PPC ClrFocus(): if this window has the focus, the manager's focus is cleared.
// Was the stand-in stub_cf::g_0x005722c0 (with a copied block of unused declarations).
#include "CXWndManager.h"
#include "CXWnd.h"

extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#pragma optimize("gty", on)
void CXWnd::ClrFocus()   // 0x005722c0
{
    CXWnd* r = (*g_ppCXWndManager)->GetFocusWnd(); // 0x00809c34; 0x005a07c0
    if (r == this) {
        (*g_ppCXWndManager)->SetFocusWnd(0); // 0x00809c34; 0x005a0770
    }
}
#pragma optimize("s", on)
