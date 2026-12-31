// 0x005722f0 CXWnd::HasFocus -- PPC HasFocus() const, MMOBUGS bool HasFocus() const: this window is the manager's focus window.
// Was the stand-in stub_hf::g_0x005722f0 (with a copied block of unused declarations).
#include "CXWndManager.h"
#include "CXWnd.h"

extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#pragma optimize("gty", on)
bool CXWnd::HasFocus() const   // 0x005722f0
{
    CXWnd* r = (*g_ppCXWndManager)->GetFocusWnd(); // 0x00809c34; 0x005a07c0
    return r == this;
}
#pragma optimize("s", on)
