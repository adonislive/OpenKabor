// 0x00573490 CXWnd::OnProcessFrame (Mac OnProcessFrame()): for a window that fades and is really visible, the mouse inside its
// screen rect restarts the hover timer; FadeDelay without it fades the window to FadedAlpha, and the mouse's return to UnfadedAlpha.
#pragma optimize("t", on)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount



#include "CXWnd.h"

// 0x00573490
int CXWnd::OnProcessFrame() {   // 0x00573490 (virtual slot 43)
    if (Fades) {
        if (IsReallyVisible()) {
            CXRect rect = GetScreenRect();
            char visible = 1;
            CXPoint coords = (*g_ppCXWndManager)->AbsMouse;   // 0x00809c34
            int mx = coords.x;
            int my = coords.y;
            if (mx >= rect.left && mx < rect.right && my >= rect.top && my < rect.bottom) {
                MouseHoverTimer = GetTickCount(); // 0x005e3118 (was (*(fn_GetTickCount*)&g_0x005e3118)())
            } else {
                if (GetTickCount() - MouseHoverTimer > FadeDelay) { // 0x005e3118 (was (*(fn_GetTickCount*)&g_0x005e3118)())
                    visible = 0;
                }
            }
            if (visible != (char)IsNotFaded) {
                IsNotFaded = visible;
                StartFade(visible ? UnfadedAlpha : FadedAlpha, FadeDuration); // 0x00573af0
            }
        }
    }
    return 0;
}
