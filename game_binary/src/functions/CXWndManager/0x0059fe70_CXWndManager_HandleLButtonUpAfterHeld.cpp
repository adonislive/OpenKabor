
// 0x0059fe70 CXWndManager::HandleLButtonUpAfterHeld (Mac, MMOBUGS EQClasses.h:5097 int HandleLButtonUpAfterHeld(CXPoint)): the release after a
// hold: in a drag or press mode it is a plain release (HandleLButtonUp 0x005a0160); otherwise sends
// CXWnd's HandleLButtonUpAfterHeld 0x00575380 to the window under the mouse and to the active window, as HandleLButtonHeld 0x0059fd80
#include "CXWnd.h"

#include "CXWndManager.h"
#pragma optimize("t", on)
int CXWndManager::HandleLButtonUpAfterHeld(CXPoint pt) {   // 0x0059fe70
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
    int istate = CursorMode;
    if (istate != 0 && istate != 0x14) {
        HandleLButtonUp(pt);   // 0x005a0160
        return result;
    }
    if (foundWnd && !forceActive) {
        if (OkayToSendMouseMessage(foundWnd)) {   // 0x0059e990
            foundWnd->HandleLButtonUpAfterHeld(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | ((unsigned int)msgType << 16));
        }
    }
    if (foundWnd != ActiveWnd && ActiveWnd) {
        ActiveWnd->HandleLButtonUpAfterHeld(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | ((unsigned int)msgType << 16));
    }
    return result;
}
#pragma optimize("", on)
