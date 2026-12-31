#include "CXWndManager.h"

// 0x00573b30 CXWnd::Minimize (MMOBUGS, Mac Minimize(bool)): starts the minimize transition (1, the screen rect kept in LocationPlaceholder)
// or the restore (2; a docked window asks its parent first), 0x7d ticks; minimizing clears a focus inside it; 0. Was the stand-in stub_sf2.
#include "CXWnd.h"
#pragma optimize("t", on)

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);  // 0x005e3118 GetTickCount IAT
extern "C" CXWndManager** g_ppCXWndManager;  // 0x00809c34; CXWnd::sm_pMgr; this code reads the manager through it







int CXWnd::Minimize(bool show)   // 0x00573b30
{
    if (show == IsMinimized)
        return 0;

    CXRect* p;
    if (IsMinimized == 0) {
        TransitionType = 1;
        TransitionDuration = 0x7d;
        p = (CXRect*)&GetScreenRect(); // 0x005751c0
        LocationPlaceholder.left = p->left;
        LocationPlaceholder.top = p->top;
        LocationPlaceholder.right = p->right;
        LocationPlaceholder.bottom = p->bottom;
    } else {
        if ((WindowStyleFlags & 0x1000) && !(WindowStyleFlags & 0x80) && ParentWnd) {
            ParentWnd->RequestDockInfo(2, this, (CXRect*)&Location);
        }
        TransitionType = 2;
        TransitionDuration = 0x7d;
    }

    FadeTickCount = GetTickCount(); // 0x005e3118 (was (*(fn_GTC_sf2*)&g_0x005e3118)())

    p = (CXRect*)&GetScreenRect(); // 0x005751c0
    TransitionRect.left= p->left;
    TransitionRect.top = p->top;
    TransitionRect.right = p->right;
    TransitionRect.bottom = p->bottom;

    if (show != 0) {
        CXWnd* focus = (*g_ppCXWndManager)->GetFocusWnd(); // 0x00809c34; 0x005a07c0
        for (CXWnd* p = focus; p != 0; p = p->ParentWnd) {
            if (p == this) {
                focus->ClrFocus(); // 0x005722c0
            }
        }
    }

    return 0;
}
#pragma optimize("", on)
