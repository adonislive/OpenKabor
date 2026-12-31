#include "CXWnd.h"


// 0x005a0770 CXWndManager::SetFocusWnd (Mac, MMOBUGS EQClasses.h:5087 CXWnd* SetFocusWnd(CXWnd*)): takes the focus off the old focus
// window (OnKillFocus, CXWnd's 0x00402317) and gives it to the window's last ParentLink ancestor (OnSetFocus, CXWnd's 0x00402317);
// returns the old one
#pragma optimize("t", on)
#include "CXWndManager.h"
CXWnd* CXWndManager::SetFocusWnd(CXWnd* wnd) {   // 0x005a0770
    CXWnd* oldFocus = FocusWnd;
    if (oldFocus)
        oldFocus->OnKillFocus((CXWnd*)(int)wnd);
    FocusWnd = wnd;
    if (wnd) {
        CXWnd* p = (CXWnd*)(wnd)->ParentLink;
        while (p) {
            FocusWnd = p;
            p = (CXWnd*)p->ParentLink;
        }
    }
    CXWnd* newFocus = FocusWnd;
    if (newFocus)
        newFocus->OnSetFocus((CXWnd*)(int)oldFocus);
    return oldFocus;
}
#pragma optimize("", on)
