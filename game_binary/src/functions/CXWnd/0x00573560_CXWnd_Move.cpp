#include "CXWndManager.h"

// 0x00573560 CXWnd::Move(CXPoint) (Mac Move(CXPoint), MMOBUGS int Move(CXPoint)): moves the window to pt, keeping its size; a docked
// window asks its parent (RequestDockInfo 0x005a7210), the manager resets the mouse state; returns OnMove 0x00402301 (new screen rect)
#pragma optimize("t", on)

#include "CXPoint.h"



#include "CXWnd.h"


extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

int CXWnd::Move(CXPoint pt)   // 0x00573560
{
    CXRect* p = &Location;
    int width = p->right - p->left;
    int height = p->bottom - p->top;
    p->left = pt.x;
    p->top = pt.y;
    p->right = pt.x + width;
    p->bottom = pt.y + height;
    if ((WindowStyleFlags & 0x1000) && ParentWnd) {
        ParentWnd->RequestDockInfo(0, this, p);
    }
    CXRect sr = GetScreenRect();
    (*g_ppCXWndManager)->CheckInvalidateLastFoundWnd(); // 0x00809c34; 0x0059e6d0
    return OnMove(sr);   // 0x00402301
}
