// 0x0059f270 CXWndManager::HandleLButtonDown (Mac, MMOBUGS EQClasses.h:5094 int HandleLButtonDown(CXPoint); our earlier name: HandleLeftMouseDown):
// moves the mouse there and finds the window under it; activates and focuses it and brings it (and its parents) to the top; sends it
// CXWnd's HandleLButtonDown 0x005752f0 (a second click within 250 ms on the same window adds 0x10); then, by the piece hit, starts a
// move, a resize (by the window's edge flags), a box press (3-5) or a scroll (7-0x10); ends a click-stick (mode 0x17); 1 when a window
// took the click

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);          // 0x005e3118 GetTickCount (IAT fn ptr)
void __cdecl TRACE_MESSAGE(const char*, ...);          // 0x005a8e00; TRACE_MESSAGE

#include "CXWndManager.h"


#pragma optimize("t", on)
#include "CXWnd.h"
int CXWndManager::HandleLButtonDown(CXPoint pt)   // 0x0059f270
{
    int oneOrOld;
    int oldSt;
    int oneJ;
    int oneR;   // Source shape: a second variable holding 1, for the mode and count stores below
    CXWnd* parentWnd;
    CXWnd* wnd;
    bool isDoubleClick;
    CXWnd* targetWindow;
    int tempValue;
    CXRect* rect;   // the rect GetScreenRect / GetHitTestRect returned. Each call runs on (CXWnd*)((char*)targetWindow + (drag->x - curX)), a zero offset, on purpose: the plain call changes the code (measured, 2208 -> 2128 B)
    int edge;
    int rectX;
    int curX;
    int curY;
    CXPoint* drag;   // DragPoint
    unsigned int delta;
    int msgType;
    int kbFlags;
    int* pk;

    msgType = 0x1d;
    pk = &kbFlags;
    HandleMouseMove(pt);   // 0x0059e9e0
    targetWindow = FindWnd(AbsMouse, &msgType);   // 0x005a0530
    kbFlags = GetKeyboardFlags();   // 0x0059e6f0
    if (targetWindow != 0 || (pt.x = 0, ActiveWnd != 0)) {
        pt.x = 1;
    }
        delta = GetTickCount() - LastClickTime;
    LastClickTime = GetTickCount();
    wnd = ActiveWnd;
    if (targetWindow != wnd && wnd != 0) {
        wnd->HandleLButtonDown(AbsMouse.x, AbsMouse.y, (msgType << 16) | kbFlags);
        goto LAB_fab0;
    }
    if (targetWindow == 0) goto LAB_fab0;
    if (OkayToSendMouseMessage(targetWindow) == 0) goto LAB_fab0;   // 0x0059e990
    ActivateWnd(targetWindow);   // 0x005a0d50
    SetFocusWnd(targetWindow);   // 0x005a0770
    oneJ = 1;
    oneR = 1;
    if (targetWindow->IsOpen != 0 && targetWindow->IsTiled == 0) {
        BringWndToTop(targetWindow, 1);   // 0x005a0b40
        wnd = targetWindow;
        parentWnd = targetWindow->ParentWnd;
        while (parentWnd != 0 && parentWnd->IsOpen != 0 && parentWnd->IsTiled == 0) {
            parentWnd->BringChildWndToTop(wnd); // 0x00574370
            wnd = wnd->ParentWnd;
            parentWnd = wnd->ParentWnd;
            oneJ = 1;
            oneR = 1;
        }
    }
    if (msgType == 2) {
        isDoubleClick = false;
        if ((CursorMode == 0 || CursorMode == 0x14) && (delta < 0xfa && targetWindow == LastClickWnd)) {
            isDoubleClick = true;
        }
        LastClickWnd = targetWindow;
        if (isDoubleClick) kbFlags = kbFlags | 0x10;
        tempValue = targetWindow->HandleLButtonDown(AbsMouse.x, AbsMouse.y, kbFlags | 0x20000);
        if (tempValue == -100) {
            pt.x = 0;
        }
        else if (tempValue < 0) {
            TRACE_MESSAGE("HandleLButtonDown failed\n");   // 0x005a8e00; 0x0062b4e4
            return pt.x;
        }
    }
    if (targetWindow->IsTiled == 0) {


        if (msgType == 6) {
            if (targetWindow->IsLocked != 0) goto LAB_fab0;
            curX = AbsMouse.x;
            curY = AbsMouse.y;
            oneOrOld = oneR;
            CursorMode = oneOrOld;
            drag = &DragPoint;
            drag->y = curY;
            drag->x = curX;
            rect = &((CXWnd*)((char*)targetWindow + (drag->y - curY)))->GetScreenRect(); // 0x005751c0
            rectX = rect->left;
            edge = rect->top;
            if (msgType == 6) goto L_iv1;
L_iv1:
            drag->x = drag->x - rectX;
            drag->y = drag->y - edge;
            wnd = ActiveWnd;
            if (wnd != targetWindow) ActiveWndCount = oneOrOld;
            else ActiveWndCount = ActiveWndCount + 1;
            ActiveWnd = targetWindow;
        }
        else if ((targetWindow->WindowStyleFlags & 0x200) == 0) {
            if (targetWindow->ParentWnd == 0 && targetWindow->IsLocked == 0) {
                oneOrOld = oneR;
                curX = AbsMouse.x;
                curY = AbsMouse.y;
                CursorMode = oneOrOld;
                drag = &DragPoint;
                drag->y = curY;
                drag->x = curX;
                rect = &((CXWnd*)((char*)targetWindow + (drag->y - curY)))->GetScreenRect(); // 0x005751c0
                rectX = rect->left;
                edge = rect->top;
                if (msgType == 6) goto L_iv2;
L_iv2:
                drag->x = drag->x - rectX;
                drag->y = drag->y - edge;
                wnd = ActiveWnd;
                if (wnd != targetWindow) ActiveWndCount = oneOrOld;
                else ActiveWndCount = ActiveWndCount + 1;
                ActiveWnd = targetWindow;
            }
        }
        else {
            oldSt = CursorMode;
            if (msgType == 0x12) {
                if ((targetWindow->ResizeEdgeFlags & 1) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 3;
                    drag = &DragPoint;
                    drag->x = curX;
                    drag->y = curY;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->x - curX)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->left;
                    edge = rect->top;
                    goto LAB_f7a8;
                }
            }
            else if (msgType == 0x11) {
                if ((targetWindow->ResizeEdgeFlags & 0x40) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 2;
                    drag = &DragPoint;
                    drag->y = curY;
                    drag->x = curX;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->y - curY)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->left;
                    edge = rect->top;
                    goto LAB_f7a8;
                }
            }
            else if (msgType == 0x14) {
                if ((targetWindow->ResizeEdgeFlags & 0x10) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 5;
                    drag = &DragPoint;
                    drag->x = curX;
                    drag->y = curY;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->x - curX)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->right;
                    goto LAB_f7a5;
                }
            }
            else if (msgType == 0x13) {
                if ((targetWindow->ResizeEdgeFlags & 0x40) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 4;
                    drag = &DragPoint;
                    drag->x = curX;
                    drag->y = curY;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->x - curX)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->right;
                    goto LAB_f7a5;
                }
            }
            else if (msgType == 0x15) {
                if ((targetWindow->ResizeEdgeFlags & 0x80) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 6;
                    drag = &DragPoint;
                    drag->y = curY;
                    drag->x = curX;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->y - curY)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->left;
                    edge = rect->top;
                    goto LAB_f7a8;
                }
            }
            else if (msgType == 0x16) {
                if ((targetWindow->ResizeEdgeFlags & 2) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 7;
                    drag = &DragPoint;
                    drag->y = curY;
                    drag->x = curX;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->y - curY)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->right;
                    edge = rect->top;
                    goto LAB_f7a8;
                }
            }
            else if (msgType == 0x17) {
                if ((targetWindow->ResizeEdgeFlags & 0x20) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 8;
                    drag = &DragPoint;
                    drag->x = curX;
                    drag->y = curY;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->x - curX)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->left;
                    goto LAB_f7a5;
                }
            }
            else if (msgType == 0x18) {
                if ((targetWindow->ResizeEdgeFlags & 8) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 9;
                    drag = &DragPoint;
                    drag->y = curY;
                    drag->x = curX;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->y - curY)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->right;
                    goto LAB_f7a5;
                }
            }
            else if (msgType == 0x19) {
                if ((targetWindow->ResizeEdgeFlags & 0x80) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 6;
                    drag = &DragPoint;
                    drag->y = curY;
                    drag->x = curX;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->y - curY)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->left;
                    edge = rect->top;
                    goto LAB_f7a8;
                }
            }
            else if (msgType == 0x1a) {
                if ((targetWindow->ResizeEdgeFlags & 0x20) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 8;
                    drag = &DragPoint;
                    drag->x = curX;
                    drag->y = curY;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->x - curX)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->left;
                    goto LAB_f7a5;
                }
            }
            else if (msgType == 0x1b) {
                if ((targetWindow->ResizeEdgeFlags & 2) != 0 && targetWindow->IsLocked == 0) {
                    curX = AbsMouse.x;
                    curY = AbsMouse.y;
                    CursorMode = 7;
                    drag = &DragPoint;
                    drag->y = curY;
                    drag->x = curX;
                    rect = &((CXWnd*)((char*)targetWindow + (drag->y - curY)))->GetScreenRect(); // 0x005751c0
                    rectX = rect->right;
                    edge = rect->top;
                    goto LAB_f7a8;
                }
            }
            else if (msgType == 0x1c && (targetWindow->ResizeEdgeFlags & 8) != 0 && targetWindow->IsLocked == 0) {
                curX = AbsMouse.x;
                curY = AbsMouse.y;
                CursorMode = 9;
                drag = &DragPoint;
                drag->x = curX;
                drag->y = curY;
LAB_f79b:
                {   // in its own block: the gotos to LAB_f7a5 below may not cross a CXRect's constructor
                rect = &((CXWnd*)((char*)targetWindow + (drag->x - curX)))->GetScreenRect(); // 0x005751c0
                rectX = rect->right;
                }
LAB_f7a5:
                edge = rect->bottom;
LAB_f7a8:
                DragPoint.x = DragPoint.x - rectX;
                drag->y = drag->y - edge;
LAB_f7d8:
                wnd = ActiveWnd;
                if (wnd != targetWindow) {
                    ActiveWndCount = 1;
                }
                else {
                    ActiveWndCount = ActiveWndCount + 1;
                }
LAB_dev1:
                ActiveWnd = targetWindow;
            }

LAB_f7d2:
            if (oldSt == CursorMode && targetWindow->ParentWnd == 0 && msgType >= 0x11 &&
                msgType <= 0x1c && targetWindow->IsLocked == 0) {
                oneOrOld = oneR;
                curX = AbsMouse.x;
                curY = AbsMouse.y;
                CursorMode = oneOrOld;
                drag = &DragPoint;
                drag->x = curX;
                drag->y = curY;
                rect = &((CXWnd*)((char*)targetWindow + (drag->x - curX)))->GetScreenRect(); // 0x005751c0
                rectX = rect->left;
                edge = rect->top;
                if (msgType == 0x11) goto L_iv14;
L_iv14:
                drag->x = drag->x - rectX;
                drag->y = drag->y - edge;
                wnd = ActiveWnd;
                if (wnd != targetWindow) ActiveWndCount = oneOrOld;
                else ActiveWndCount = ActiveWndCount + 1;
                ActiveWnd = targetWindow;
            }
        }
    }
LAB_f83a:
    if (msgType == 5 || msgType == 3 || msgType == 4) {
LAB_534:
        if (ActiveWnd != targetWindow) {
            oneOrOld = 1;
            ActiveWnd = targetWindow;
            ActiveWndCount = oneOrOld;
            PressedPiece = msgType;
            CursorMode = 0x15;
            goto LAB_f885;
        }
        ActiveWndCount = ActiveWndCount + 1;
        oneOrOld = 1;
        ActiveWnd = targetWindow;
        PressedPiece = msgType;
        CursorMode = 0x15;
        if (ActiveWnd != targetWindow) goto LAB_fo;   // Source shape: never true (ActiveWnd was just set); it keeps eqgame's code
        goto LAB_f885;
    }
LAB_fo:
    oneOrOld = oneR;
LAB_f885:
    if (msgType == 7) {
        CursorMode = 0xa;
        if (ActiveWnd != targetWindow) { ActiveWndCount = oneOrOld; if (oneOrOld < 2) goto L_g1; goto L_g1; }
        else ActiveWndCount = ActiveWndCount + 1;
L_g1:
        ActiveWnd = targetWindow;
        targetWindow->OnVScroll(0, 0);
    }
    if (msgType == 8) {
        CursorMode = 0xd;
        if (ActiveWnd != targetWindow) { ActiveWndCount = oneOrOld; if (oneOrOld < 2) goto L_g2; goto L_g2; }
        else ActiveWndCount = ActiveWndCount + 1;
L_g2:
        ActiveWnd = targetWindow;
        targetWindow->OnVScroll(2, 0);
    }
    if (msgType == 0xa) {
        CursorMode = 0xb;
        if (ActiveWnd != targetWindow) { ActiveWndCount = oneOrOld; if (oneOrOld < 2) goto L_g3; goto L_g3; }
        else ActiveWndCount = ActiveWndCount + 1;
L_g3:
        ActiveWnd = targetWindow;
        targetWindow->OnVScroll(5, 0);
    }
    if (msgType == 0xb) {
        CursorMode = 0xc;
        if (ActiveWnd != targetWindow) { ActiveWndCount = oneOrOld; if (oneOrOld < 2) goto L_g4; goto L_g4; }
        else ActiveWndCount = ActiveWndCount + 1;
L_g4:
        ActiveWnd = targetWindow;
        targetWindow->OnVScroll(6, 0);
    }
    if (msgType == 9) {
        curX = AbsMouse.x;
        curY = AbsMouse.y;
        CursorMode = 0xe;
        drag = &DragPoint;
        drag->x = curX;
        drag->y = curY;
        rect = &((CXWnd*)((char*)targetWindow + (drag->x - curX)))->GetHitTestRect(9);
        rectX = rect->left;
        edge = rect->top;
        if (msgType == 9) goto L_iv9;
L_iv9:
        drag->x = drag->x - rectX;
        drag->y = drag->y - edge;
        if (ActiveWnd != targetWindow) { ActiveWndCount = oneOrOld; if (oneOrOld < 2) goto L_g5; goto L_g5; }
        else ActiveWndCount = ActiveWndCount + 1;
L_g5:
        ActiveWnd = targetWindow;
    }
    if (msgType == 0xc) {
        CursorMode = 0xf;
        if (ActiveWnd != targetWindow) { ActiveWndCount = oneOrOld; if (oneOrOld < 2) goto L_g6; goto L_g6; }
        else ActiveWndCount = ActiveWndCount + 1;
L_g6:
        ActiveWnd = targetWindow;
        targetWindow->OnHScroll(0, 0);
    }
    if (msgType == 0xd) {
        CursorMode = 0x10;
        if (ActiveWnd != targetWindow) { ActiveWndCount = oneOrOld; if (oneOrOld < 2) goto L_g7; goto L_g7; }
        else ActiveWndCount = ActiveWndCount + 1;
L_g7:
        ActiveWnd = targetWindow;
        targetWindow->OnHScroll(2, 0);
    }
    if (msgType == 0xe) {
        curX = AbsMouse.x;
        curY = AbsMouse.y;
        CursorMode = 0x11;
        drag = &DragPoint;
        drag->x = curX;
        drag->y = curY;
        rect = &((CXWnd*)((char*)targetWindow + (drag->x - curX)))->GetHitTestRect(0xe);
        rectX = rect->left;
        edge = rect->top;
        if (msgType == 0xe) goto L_ive;
L_ive:
        drag->x = drag->x - rectX;
        drag->y = drag->y - edge;
        if (ActiveWnd != targetWindow) { ActiveWndCount = oneOrOld; if (oneOrOld < 2) goto L_g8; goto L_g8; }
        else ActiveWndCount = ActiveWndCount + 1;
L_g8:
        ActiveWnd = targetWindow;
    }
    if (msgType == 0xf) {
        CursorMode = 0x12;
        if (ActiveWnd != targetWindow) { ActiveWndCount = oneOrOld; if (oneOrOld < 2) goto L_g9; goto L_g9; }
        else ActiveWndCount = ActiveWndCount + 1;
L_g9:
        ActiveWnd = targetWindow;
        targetWindow->OnHScroll(5, 0);
    }
    if (msgType == 0x10) {
        CursorMode = 0x13;
        if (ActiveWnd != targetWindow) ActiveWndCount = 1;
        else ActiveWndCount = ActiveWndCount + 1;
        ActiveWnd = targetWindow;
        targetWindow->OnHScroll(6, 0);
    }

LAB_fab0:
    if (CursorMode == 0x17 && ClickStickInfo.StickData != 0) {
        CursorMode = 0;
        if (targetWindow != 0) {
            ClickStickInfo.TargetWnd = targetWindow;
            ClickStickInfo.Points.right = AbsMouse.x;
            ClickStickInfo.Points.bottom = AbsMouse.y;
            targetWindow->OnClickStick(&ClickStickInfo, (msgType << 16) | kbFlags, 0);
        }
    }
    return pt.x;
}
