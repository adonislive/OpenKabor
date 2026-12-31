extern int g_0x00809dc8; // 0x00809dc8; g_nLastFoundHTCode (CXWndManager.h), the hit type FindWnd 0x005a0530 caches with its last window
extern int g_FindWndLastPointX; // 0x00809dd0; the x of the last point FindWnd 0x005a0530 searched (its cache)
extern int g_FindWndLastPointY; // 0x00809dd4; the y of the last point FindWnd 0x005a0530 searched (its cache)

#include "CSidlManager.h"

#include "EQMisc.h"   // mouse_hover_window
class CXWnd; extern "C" CXWnd* g_0x00809dd8;   // mouse_hover_window


#include "CXStr.h"   // before the "t" pragma, so CXStr's out-of-line ~CXStr 0x00402247 / copy ctor 0x0040221d keep the binary's /Os forms (as 0x0056e680)
#pragma optimize("t", on)   // moved above the header so its inline array dtor's copy takes the binary's "t" form (0x005705e0, 40 B)
#include "CXWndManager.h"

// 0x0059dcf0 CXWndManager::CXWndManager (Mac, MMOBUGS EQClasses.h:5074 CXWndManager(CSidlManager*)): sets the manager up (the mouse at
// 0x140, 0xF0 and relative, the key states off, no focus / active / modal window), invalidates FindWnd 0x005a0530's cache, and uses
// the CSidlManager it is given or makes and owns a new one
CXWndManager::CXWndManager(CSidlManager* param)   // 0x0059dcf0
  : FocusWnd(0), ActiveWnd(0), AbsMouse(0, 0),   // zeroed at member init (the body stores them again), as the binary does
    DragPoint(0, 0), DragStartX(0), DragStartY(0), DragPos(0, 0)
{
    // vptr 0x005eb24c: stored by the compiler here (virtual ~CXWndManager)
    DrawWindowsEnabled = 1;
    ShiftKeyState = 0;
    ControlKeyState = 0;
    AltKeyState = 0;
    RightAltKeyState = 0;
    CapsLockState = 0;
    EdgeHitCounts = 0;
    AbsMouse.x = 0x140;
    AbsMouse.y = 0xf0;
    MouseIsRelative = 1;
    CursorMode = 0;
    Unknown059 = 0;
    ModalOn = 0;
    ActiveWndCount = 0;
    Unknown02C = 0;
    FocusWnd = 0;
    ActiveWnd = 0;
    LastClickWnd = 0;
    ModalWnd = 0;
    Hovered = 0;

    g_FindWndLastPointX = (int)0xfff0bdc0;   // 0x00809dd0
    g_FindWndLastPointY = (int)0xfff0bdc0;   // 0x00809dd4
    mouse_hover_window = 0;   // 0x00809dd8
    g_nLastFoundHTCode = 0;   // 0x00809dc8

    LastMouseMoveTime = 0;
    LastClickTime = 0;
    LastKeyTime = 0;
    LastKeyCode = 0;
    SystemFont = 0;

    if (!param) {
        g_pSidlManager = new CSidlManager();   // 0x00809dbc
        OwnsSidlManager = 1;
    } else {
        g_pSidlManager = param;   // 0x00809dbc
        OwnsSidlManager = 0;
    }

    ScreenWidth = 0;
    ScreenHeight = 0;
}

#pragma optimize("", on)
