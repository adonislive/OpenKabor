#include "CXWndManager.h"

// 0x00572310 CXWnd::Show (Mac Show(bool, bool)): shows or hides the window (a hidden one brought to the top first when asked);
// hiding clears the mouse-over and untiles it (Tile 0x00573ae0); the hover timer restarts and the window fades to UnfadedAlpha
#pragma optimize("t", on)

extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount



#include "CXWnd.h"
// left on purpose: 0x00573ae0 is the free stdcall function CXWnd_Tile (folded with CTabWnd's slot 63); eqgame's Show calls it as a
// member on this window, which this file models with a member pointer of the one-method type below.
struct CXWnd_h_572310 { int Tile(bool); };   // 0x00573ae0
int __stdcall CXWnd_Tile(bool tile);   // the definer's declaration (?CXWnd_Tile@@YGH_N@Z, 0x00573ae0)

int CXWnd::Show(char show, char bringToTop) {   // 0x00572310
    if (!IsVisible && show && bringToTop) {
        BringToFront(1); // 0x00573a80
    }
    IsVisible = show;
    (*g_ppCXWndManager)->OnWindowShown(this, show); // 0x00809c34; 0x005a0ac0
    if (!show) {
        IsMouseOver = show;
        union { int (__stdcall* f)(bool); int (CXWnd_h_572310::*m)(bool); } u;   // 0x00573ae0: the definer's stdcall free function, called as a member of this window
        u.f = &::CXWnd_Tile;   // 0x00573ae0
        (((CXWnd_h_572310*)this)->*u.m)(false);
    }
    MouseHoverTimer = GetTickCount(); // 0x005e3118 (was (*(fn_GetTickCount*)&g_0x005e3118)())
    IsNotFaded = 1;
    StartFade(UnfadedAlpha, 0); // 0x00573af0
    OnShow();
    return 0;
}
