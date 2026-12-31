#include "CXWnd.h"
#include "CXWndManager.h"
#include "CXPoint.h"
// 0x005a02f0 CXWndManager::HandleRButtonDown (Mac, MMOBUGS EQClasses.h:5099 int HandleRButtonDown(CXPoint); our earlier name: ShowContextMenu,
// after Zeal's call handle CXWndShowContextMenu): moves the mouse there; sends CXWnd's HandleRButtonDown 0x005753b0 to the window under
// it (one that blocks right clicks takes them only on its scroll pieces 7-0x10) and to the active window; ends a click-stick (mode
// 0x17) on the window under the mouse (OnClickStick 0x005749f0); 1 when there is such a window

#pragma optimize("t", on)
int CXWndManager::HandleRButtonDown(CXPoint pt) {   // 0x005a02f0
    int msgType = 0x1d;
    HandleMouseMove(pt);   // 0x0059e9e0
    CXWnd* foundWnd = FindWnd(AbsMouse, &msgType);   // 0x005a0530
    unsigned int flags = GetKeyboardFlags(); // 0x0059e6f0

    char skipFoundWnd;
    if (!foundWnd || (foundWnd->DisableRightClick && (msgType < 7 || msgType > 0x10))) {
        skipFoundWnd = 1;
    } else {
        skipFoundWnd = 0;
    }

    int result;
    if ((foundWnd && !skipFoundWnd) || ActiveWnd) {
        result = 1;
    } else {
        result = 0;
    }

    if (foundWnd && !skipFoundWnd) {
        if (OkayToSendMouseMessage(foundWnd)) { // 0x0059e990
            foundWnd->HandleRButtonDown(AbsMouse.x, AbsMouse.y, ((unsigned int)msgType << 16) | flags);
        }
    }

    if (foundWnd != ActiveWnd && ActiveWnd) {
        ActiveWnd->HitTest(AbsMouse, &msgType);   // slot 51
        ActiveWnd->HandleRButtonDown(AbsMouse.x, AbsMouse.y, ((unsigned int)msgType << 16) | flags);
    }

    if (CursorMode == 0x17 && ClickStickInfo.StickData != 0) {
        CursorMode = 0;
        if (foundWnd) {
            // left on purpose: SourceWnd and Points.top keep their casts; the plain TargetWnd = SourceWnd; Points.right = Points.left;
            // Points.bottom = Points.top; changes the code (measured)
            CXWnd* source = *(CXWnd* volatile*)&ClickStickInfo.SourceWnd;
            int sourceY = *(volatile int*)&ClickStickInfo.Points.top;
            ClickStickInfo.TargetWnd = source;
            ClickStickInfo.Points.right = ClickStickInfo.Points.left;
            ClickStickInfo.Points.bottom = sourceY;
            foundWnd->OnClickStick(&ClickStickInfo, ((unsigned int)msgType << 16) | flags, 1);   // slot 30; the click-stick info at +0x90 (CXWndManager's own pass)
        }
    }

    return result;
}
#pragma optimize("", on)
