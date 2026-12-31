
// 0x0059fd80 CXWndManager::HandleLButtonHeld (Mac, MMOBUGS EQClasses.h:5095 int HandleLButtonHeld(CXPoint); our earlier name: HandleLeftMouseHold):
// moves the mouse there; in the normal modes sends CXWnd's HandleLButtonHeld 0x00575350 to the window under it (when it may get mouse
// messages, OkayToSendMouseMessage 0x0059e990; a window that blocks clicks takes them only on its scroll pieces 7-0x10) and to the
// active window; 1 when there is such a window
#include "CXWnd.h"

#include "CXWndManager.h"
#pragma optimize("t", on)
int CXWndManager::HandleLButtonHeld(CXPoint pt) {   // 0x0059fd80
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
    if (istate == 0 || istate == 0x14) {
        if (foundWnd && !forceActive) {
            if (OkayToSendMouseMessage(foundWnd)) {   // 0x0059e990
                foundWnd->HandleLButtonHeld(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | ((unsigned int)msgType << 16));
            }
        }
        if (foundWnd != ActiveWnd && ActiveWnd) {
            ActiveWnd->HandleLButtonHeld(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | ((unsigned int)msgType << 16));
        }
    }
    return result;
}
#pragma optimize("", on)
