
// 0x0059f1c0 CXWndManager::HandleWheelMove (Mac, MMOBUGS EQClasses.h:5103 int HandleWheelMove(int)): in the normal modes passes the wheel move
// to the window under the mouse and to the active window; 0 when a window took it
#include "CXWnd.h"

#include "CXWndManager.h"
#pragma optimize("t", on)
int CXWndManager::HandleWheelMove(int wheelDelta) {   // 0x0059f1c0
    int result = 1;
    int istate = CursorMode;
    if (istate == 0 || istate == 0x14) {
        int msgType = 0x1d;
        CXWnd* foundWnd = FindWnd(AbsMouse, &msgType);   // 0x005a0530
        if (foundWnd) {
            foundWnd->HandleWheelMove(AbsMouse.x, AbsMouse.y, wheelDelta, GetKeyboardFlags() | ((unsigned int)msgType << 16));
            result = 0;
        }
        if (foundWnd != ActiveWnd && ActiveWnd) {
            ActiveWnd->HandleWheelMove(AbsMouse.x, AbsMouse.y, wheelDelta, GetKeyboardFlags() | ((unsigned int)msgType << 16));
            return 0;
        }
    }
    return result;
}
#pragma optimize("", on)
