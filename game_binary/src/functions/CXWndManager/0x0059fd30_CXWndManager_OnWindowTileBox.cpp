
#pragma pack(push, 1)

#include "CXWnd.h"


#pragma pack(pop)

// 0x0059fd30 CXWndManager::OnWindowTileBox (MMOBUGS EQClasses.h:5107 int OnWindowTileBox(CXWnd*); our earlier name: MaximizeWindow): for a
// window with a tile box (style 0x10) calls its OnTileBox (CXWnd's 0x00573aa0), takes the focus off it and lowers the active count; 0
#pragma optimize("t", on)
#include "CXWndManager.h"
int CXWndManager::OnWindowTileBox(CXWnd* wnd) {   // 0x0059fd30
    if (wnd->WindowStyleFlags & 0x10) {
        wnd->OnTileBox();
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
#pragma optimize("", on)
