// 0x005a0160 CXWndManager::HandleLButtonUp (Mac, MMOBUGS EQClasses.h:5096 int HandleLButtonUp(CXPoint); our earlier name: handleLeftMouseClick):
// moves the mouse there; in the normal modes sends CXWnd's HandleLButtonUp 0x00575320 to the window under it and to the active
// window; in mode 0x15 a release on the pressed box minimizes, tiles or closes the window (OnWindowMinimizeBox 0x0059fce0,
// OnWindowTileBox 0x0059fd30, OnWindowCloseBox 0x0059fc50); in mode 0x16 drops the drag on it (OnDragDrop 0x005749a0); then ends the
// mode; 1 when there is a window

#include "CXWnd.h"
#include "CXWndManager.h"
#include "CXPoint.h"
#pragma optimize("t", on)
int CXWndManager::HandleLButtonUp(CXPoint pt)   // 0x005a0160
{
    int hitTestCode = 0x1d;
    HandleMouseMove(pt);   // 0x0059e9e0
    CXWnd* targetWindow = FindWnd(AbsMouse, &hitTestCode);   // 0x005a0530
    if (targetWindow == 0 && ActiveWnd == 0)
        pt.x = 0;
    else
        pt.x = 1;
    if (CursorMode == 0 || CursorMode == 0x14) {
        if (targetWindow && OkayToSendMouseMessage(targetWindow)) {   // 0x0059e990
            int r = targetWindow->HandleLButtonUp(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | (hitTestCode << 16));   // 0x0059e6f0
            if (r == -100)
                pt.x = 0;
        }
        if (targetWindow != ActiveWnd && ActiveWnd) {
            ActiveWnd->HitTest(AbsMouse, &hitTestCode);   // slot 51
            ActiveWnd->HandleLButtonUp(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | (hitTestCode << 16));   // 0x0059e6f0
        }
    }
    if (CursorMode == 0x15) {
        if (hitTestCode == PressedPiece && targetWindow == ActiveWnd) {
            switch (hitTestCode) {
            case 3:
                OnWindowMinimizeBox(targetWindow);   // 0x0059fce0
                break;
            case 4:
                OnWindowTileBox(targetWindow);   // 0x0059fd30
                break;
            case 5:
                OnWindowCloseBox(targetWindow);   // 0x0059fc50
                break;
            }
        }
        int c = ActiveWndCount;
        CursorMode = 0;
        ActiveWndCount = c - 1;
        if (ActiveWndCount <= 0)
            ActiveWnd = 0;
    }
    if (CursorMode == 0x16) {
        // left on purpose: the mouse-position reads and the DragPos stores keep their casts so both loads come first and DragPos.x is stored
        // before .y after the CursorMode / DragTargetWnd stores; plain reads and stores, or CXPoint p = AbsMouse; ... DragPos = p, reorder them (measured)
        int sx = *(volatile int*)&AbsMouse.x;
        int sy = *(volatile int*)&AbsMouse.y;
        CursorMode = 0;
        DragTargetWnd = targetWindow;
        *(volatile int*)&DragPos.x = sx;
        *(volatile int*)&DragPos.y = sy;
        targetWindow->OnDragDrop((SDragDropInfo*)&Unknown06C[0]);   // slot 27 (CXWnd's 0x005749a0): OnDragDrop receives the manager's +0x6C block, as the SDragDropInfo* Mac gives its parameter
    }
    if (CursorMode != 0) {
        int c = ActiveWndCount;
        CursorMode = 0;
        ActiveWndCount = c - 1;
        if (ActiveWndCount <= 0)
            ActiveWnd = 0;
    }
    return pt.x;
}
