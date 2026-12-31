
// 0x0059e990 CXWndManager::OkayToSendMouseMessage (MMOBUGS EQClasses.h:5079 bool OkayToSendMouseMessage(CXWnd*) const; our earlier name:
// IsWindowInteractable): 1 when the window may get a mouse message: it is the active window, or it is enabled and no modal window is
// up, or it is the modal window or inside it (IsDescendantOf 0x00574e50)
#pragma optimize("t", on)
#include "CXWndManager.h"
bool CXWndManager::OkayToSendMouseMessage(CXWnd* wnd) const {   // 0x0059e990
    if (!wnd)
        return 0;
    if (wnd == ActiveWnd)
        return 1;
    if (!wnd->IsEnabled)
        return 0;
    if (!ModalOn)
        return 1;
    if (ModalWnd == wnd)
        return 1;
    if (wnd->IsDescendantOf(ModalWnd))
        return 1;
    return 0;
}
#pragma optimize("", on)
