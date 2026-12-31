// 0x00574a80 CXWnd::Center -- PPC Center(): centres the window in its parent's screen rect (style 0x80) or the screen.
// The parent size is a CXSize object assigned from a temporary in each arm.

#pragma optimize("t", on)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

struct CXPoint_lf { int x, y; CXPoint_lf(int a, int b) { x = a; y = b; } };
struct CXSize_lf  { int cx, cy; CXSize_lf() {} CXSize_lf(int a, int b) { cx = a; cy = b; } };

struct CXRect_lf {
    int left, top, right, bottom;
    CXRect_lf() {}
    CXRect_lf(CXPoint_lf tl, CXSize_lf s) {
        right = tl.x + s.cx;
        top = tl.y;
        left = tl.x;
        bottom = tl.y + s.cy;
    }
};

#include "CXWnd.h"
void CXWnd::Center()   // 0x00574a80
{
    CXRect_lf rect;
    CXSize_lf ps;

    if ((WindowStyleFlags & 0x80) && ParentWnd) {
        CXRect_lf* r = (CXRect_lf*)(&ParentWnd->GetScreenRect()); // 0x005751c0
        ps = CXSize_lf(r->right - r->left, r->bottom - r->top);
    } else {
        ps = CXSize_lf((*g_ppCXWndManager)->ScreenWidth,   // 0x00809c34
                       (*g_ppCXWndManager)->ScreenHeight);   // 0x00809c34
    }

    CXRect_lf* rel1 = (CXRect_lf*)&GetRelativeRect(); // 0x005750c0
    int newLeft = ((rel1->left - rel1->right) + ps.cx) / 2;

    CXRect_lf* rel2 = (CXRect_lf*)&GetRelativeRect(); // 0x005750c0
    int newTop = ((rel2->top - rel2->bottom) + ps.cy) / 2;

    CXRect_lf* rel3 = (CXRect_lf*)&GetRelativeRect(); // 0x005750c0
    MoveAndInvalidate(*(CXRect*)&(CXRect_lf(CXPoint_lf(newLeft, newTop), // 0x00573600
                           CXSize_lf(rel3->right - rel3->left, rel3->bottom - rel3->top))));
}
#pragma optimize("", on)
