#include "CXWnd.h"
#include "CXWndManager.h"

// 0x0059fc50 CXWndManager::OnWindowCloseBox (Mac, MMOBUGS EQClasses.h:5105 int OnWindowCloseBox(CXWnd*); our earlier name: HideWindow): for a
// window with a close box (style 8) hides it (Show 0x00572310) and untiles it (CXWnd_Tile 0x00573ae0), tells a docked window's
// (style 0x1000) parent (RequestDockInfo 0x005a7210, with 3), notifies it (WndNotification 0x00575470, with 9), deactivates it
// (Deactivate 0x0056e0b0), takes the focus off it and lowers the active count; 0
#pragma optimize("t", on)
int __stdcall CXWnd_Tile(bool tile);   // the definer's declaration (?CXWnd_Tile@@YGH_N@Z, 0x00573ae0)
int CXWndManager::OnWindowCloseBox(CXWnd* wnd) {   // 0x0059fc50
    if (wnd->WindowStyleFlags & 8) {
        wnd->Show(0, 1); // 0x00572310
        union { int (__stdcall* f)(bool); int (CXWnd::*m)(bool); } u;   // 0x00573ae0: the definer's stdcall free function, called as a member of wnd
        u.f = &::CXWnd_Tile;   // 0x00573ae0
        (wnd->*u.m)(false);
        if ((wnd->WindowStyleFlags & 0x1000)) {
            CXWnd* parent = wnd->ParentWnd;
            if (parent)
                parent->RequestDockInfo(3, wnd, 0);   // slot 49
        }
        wnd->WndNotification(0, 9, 0);   // slot 33
        wnd->Deactivate();   // slot 34
        CXWnd* fc = FocusWnd;   // the focus window
        if (fc == wnd) {
            fc->OnKillFocus(0);   // slot 42
            FocusWnd = 0;
        }
        if (ActiveWnd == wnd) {
            int n = --ActiveWndCount;
            if (n <= 0)
                ActiveWnd = 0;
        }
    }
    return 0;
}
#pragma optimize("", on)
