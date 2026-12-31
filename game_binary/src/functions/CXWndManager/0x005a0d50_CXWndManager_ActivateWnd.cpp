
#pragma pack(push, 1)

#include "CXWnd.h"


#pragma pack(pop)

// 0x005a0d50 CXWndManager::ActivateWnd (Mac, MMOBUGS EQClasses.h:5088 int ActivateWnd(CXWnd*)): makes the window, or its nearest parent with
// style 0x4000, the modal window (ModalWnd) and calls its OnActivate (CXWnd's 0x00402317) with the previous one; 0
#pragma optimize("gty", on)
#include "CXWndManager.h"
int CXWndManager::ActivateWnd(CXWnd* w) {   // 0x005a0d50
    if (!w) return 0;
    CXWnd* prev = ModalWnd;
    while (1) {
        if (w->WindowStyleFlags & 0x4000) break;
        w = w->ParentWnd;
        if (!w) return 0;
    }
    ModalWnd = w;
    w->OnActivate(prev);   // CXWnd vtable slot 47
    return 0;
}
#pragma optimize("s", on)
