#include "CXWndManager.h"
// 0x00573600 CXWnd::MoveAndInvalidate(CXRect): moves and sizes the window to r when r is at least its minimum size -- OnResize 0x00558891 if
// the size changed, the manager's mouse state reset, then what OnMove 0x00402301 returns for the old screen rect; 0 when r is too small
// Left on purpose (measured): Mac calls it Move(CXRect) and MMOBUGS CXWnd__Move1 (its overload number); our name is
// Zeal's game_functions.h handle. Declared as a second CXWnd::Move, the CTrackingWnd ctor 0x00437f45 compiles to 850 bytes, not
// 848 (at any of six places in the class), the flip CXWnd.h's RuntimeTypes note records, so the name stays.
#pragma optimize("t", on)

struct CXSize { int cx, cy; };




extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"

int CXWnd::MoveAndInvalidate(CXRect r)   // 0x00573600
{
    CXSize minSize;
    GetMinSize(&minSize);

    if (r.right - r.left >= minSize.cx && r.bottom - r.top >= minSize.cy) {
        if ((WindowStyleFlags & 0x1000) && ParentWnd) {
            ParentWnd->RequestDockInfo(0, this, &r);
        }

        CXRect oldScreen = GetScreenRect();

        Location.bottom = r.bottom;
        Location.top = r.top;
        Location.left = r.left;
        Location.right = r.right;

        if (r.bottom - r.top != oldScreen.bottom - oldScreen.top ||
            r.right - r.left != oldScreen.right - oldScreen.left) {
            OnResize(oldScreen.right - oldScreen.left, oldScreen.bottom - oldScreen.top);
        }

        (*g_ppCXWndManager)->CheckInvalidateLastFoundWnd(); // 0x00809c34; 0x0059e6d0

        return OnMove(oldScreen);
    }
    return 0;
}

#pragma optimize("", on)
