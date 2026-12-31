#include "CXPoint.h"
// 0x005873c0 CStmlWnd::OnMove (Mac, MMOBUGS OnMove(CXRect); slot 36): marks the text for parsing (ParseWhenIdle) when the window's size
// changed (GetScreenRect 0x005751c0), then hit-tests the mouse (HitTest, slot 51, CXWnd's 0x00571360) and passes it to HandleMouseMove
// 0x00587f20 with the keyboard flags (GetKeyboardFlags 0x0059e6f0); 0
#pragma optimize("t", on)
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
#include "CStmlWnd.h"
#include "CXWnd.h"
int CStmlWnd::OnMove(CXRect r)   // 0x005873c0
{
    CXRect* p;
    if (r.right - r.left != (p = &GetScreenRect())->right - p->left || // 0x005751c0
        r.bottom - r.top != (p = &GetScreenRect())->bottom - p->top) // 0x005751c0
        ParseWhenIdle = 1;
    int x = 0;
    CXPoint cur = (*g_ppCXWndManager)->AbsMouse;   // 0x00809c34
    HitTest(cur, &x);
    HandleMouseMove(cur.x, cur.y, (*g_ppCXWndManager)->GetKeyboardFlags() | (x << 16));   // 0x00809c34
    return 0;
}
#pragma optimize("", on)
