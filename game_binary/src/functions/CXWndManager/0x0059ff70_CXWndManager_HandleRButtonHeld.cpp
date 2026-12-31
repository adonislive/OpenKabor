
// 0x0059ff70 CXWndManager::HandleRButtonHeld (Mac, MMOBUGS EQClasses.h:5100 int HandleRButtonHeld(CXPoint); our earlier name: HandleRightMouseHold):
// as HandleLButtonHeld 0x0059fd80, with the right button (CXWnd's HandleRButtonHeld 0x00575410 to the windows)
#include "CXWnd.h"

#include "CXWndManager.h"
#pragma optimize("t", on)
int CXWndManager::HandleRButtonHeld(CXPoint pt) {   // 0x0059ff70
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
                foundWnd->HandleRButtonHeld(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | ((unsigned int)msgType << 16));
            }
        }
        if (foundWnd != ActiveWnd && ActiveWnd) {
            ActiveWnd->HandleRButtonHeld(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | ((unsigned int)msgType << 16));
        }
    }
    return result;
}
#pragma optimize("", on)
