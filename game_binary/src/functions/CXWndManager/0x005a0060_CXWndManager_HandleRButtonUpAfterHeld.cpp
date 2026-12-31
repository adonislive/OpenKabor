
// 0x005a0060 CXWndManager::HandleRButtonUpAfterHeld (Mac, MMOBUGS EQClasses.h:5102 int HandleRButtonUpAfterHeld(CXPoint)): as
// HandleLButtonUpAfterHeld 0x0059fe70, with the right button (CXWnd's HandleRButtonUpAfterHeld 0x00575440 to the windows;
// HandleRButtonUp 0x005a0440 in the other modes)
#include "CXWnd.h"

#include "CXWndManager.h"
#pragma optimize("t", on)
int CXWndManager::HandleRButtonUpAfterHeld(CXPoint pt) {   // 0x005a0060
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
        HandleRButtonUp(pt);   // 0x005a0440
        return result;
    }
    if (foundWnd && !forceActive) {
        if (OkayToSendMouseMessage(foundWnd)) {   // 0x0059e990
            foundWnd->HandleRButtonUpAfterHeld(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | ((unsigned int)msgType << 16));
        }
    }
    if (foundWnd != ActiveWnd && ActiveWnd) {
        ActiveWnd->HandleRButtonUpAfterHeld(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | ((unsigned int)msgType << 16));
    }
    return result;
}
#pragma optimize("", on)
