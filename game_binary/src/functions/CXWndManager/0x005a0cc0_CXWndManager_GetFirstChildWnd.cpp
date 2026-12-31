#include "CXWnd.h"


// 0x005a0cc0 CXWndManager::GetFirstChildWnd (Mac, MMOBUGS EQClasses.h:5084 CXWnd* GetFirstChildWnd(const CXWnd*) const, eqgame.h:264
// 0x5A0CC0): the first window in the list whose parent is the given window
#pragma optimize("t", on)
#include "CXWndManager.h"
CXWnd* CXWndManager::GetFirstChildWnd(const CXWnd* parent) const {   // 0x005a0cc0
    int count = Windows.count;
    for (int i = 0; i < count; i++) {
        CXWnd* wnd = Windows[i];
        if (wnd && wnd->ParentWnd == parent)
            return wnd;
    }
    return 0;
}
#pragma optimize("", on)
