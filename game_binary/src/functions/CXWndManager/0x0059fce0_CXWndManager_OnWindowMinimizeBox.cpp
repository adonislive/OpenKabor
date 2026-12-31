
#pragma pack(push, 1)

#include "CXWnd.h"


#pragma pack(pop)

// 0x0059fce0 CXWndManager::OnWindowMinimizeBox (Mac, MMOBUGS EQClasses.h:5106 int OnWindowMinimizeBox(CXWnd*); our earlier name: MinimizeWindow):
// for a window with a minimize box (style 0x20) calls its OnMinimizeBox (CXWnd's 0x00402306), takes the focus off it and lowers the
// active count; 0
#pragma optimize("t", on)
#include "CXWndManager.h"
int CXWndManager::OnWindowMinimizeBox(CXWnd* wnd) {   // 0x0059fce0
    if (wnd->WindowStyleFlags & 0x20) {
        wnd->OnMinimizeBox();
        CXWnd* fc = FocusWnd;
        if (fc == wnd) {
            fc->OnKillFocus(0);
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
