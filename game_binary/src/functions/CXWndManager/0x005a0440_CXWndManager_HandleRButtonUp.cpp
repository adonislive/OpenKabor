#include "CXWnd.h"

// 0x005a0440 CXWndManager::HandleRButtonUp (Mac, MMOBUGS EQClasses.h:5101 int HandleRButtonUp(CXPoint)): moves the mouse there; sends
// CXWnd's HandleRButtonUp 0x005753e0 to the window under it and to the active window (after its HitTest 0x00571360); 1 when there is
// such a window
#include "CXPoint.h"

#include "CXWndManager.h"
#pragma optimize("t", on)
int CXWndManager::HandleRButtonUp(CXPoint pt) {   // 0x005a0440
    int msgType = 0x1d;
    HandleMouseMove(pt);   // 0x0059e9e0
    CXWnd* foundWnd = FindWnd(AbsMouse, &msgType);   // 0x005a0530
    char forceActive;
    if (foundWnd && (!foundWnd->DisableRightClick || (msgType >= 7 && msgType <= 0x10))) {
        forceActive = 0;
    } else {
        forceActive = 1;
    }
    int result;
    if ((foundWnd && !forceActive) || ActiveWnd) {
        result = 1;
    } else {
        result = 0;
    }
    if (foundWnd && !forceActive) {
        if (OkayToSendMouseMessage(foundWnd)) {   // 0x0059e990
            foundWnd->HandleRButtonUp(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | ((unsigned int)msgType << 16));
        }
    }
    if (foundWnd != ActiveWnd && ActiveWnd) {
        ActiveWnd->HitTest(AbsMouse, &msgType);
        ActiveWnd->HandleRButtonUp(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | ((unsigned int)msgType << 16));
    }
    return result;
}
#pragma optimize("", on)
