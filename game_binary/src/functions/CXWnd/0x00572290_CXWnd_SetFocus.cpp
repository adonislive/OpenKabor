#include "CXWndManager.h"

extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

// 0x00572290 CXWnd::SetFocus (Mac SetFocus(), MMOBUGS CXWnd* SetFocus()): activates the window if not active, then focuses it
#pragma optimize("gty", on)
#include "CXWnd.h"
CXWnd* CXWnd::SetFocus() {   // 0x00572290
    if (!IsActive()) { // 0x00574e40
        (*g_ppCXWndManager)->ActivateWnd(this); // 0x00809c34; 0x005a0d50
    }
    return (*g_ppCXWndManager)->SetFocusWnd(this); // 0x00809c34; 0x005a0770
}
#pragma optimize("s", on)
