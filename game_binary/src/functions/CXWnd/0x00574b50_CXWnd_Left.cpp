// 0x00574b50 CXWnd::Left (MMOBUGS, Mac Left()): moves the window to x 0, centred vertically in its parent's screen rect (style 0x80)
// or the screen, keeping its size (MoveAndInvalidate 0x00573600)
// Source shape: the new rect is built from a top-left point and a size (right = x + cx, bottom = y + cy), the original's add order
#pragma optimize("t", on)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

struct CXPoint_lf { int x, y; CXPoint_lf(int a, int b) { x = a; y = b; } };
struct CXSize_lf  { int cx, cy; CXSize_lf(int a, int b) { cx = a; cy = b; } };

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

void CXWnd::Left()   // 0x00574b50
{
    CXRect_lf rect;
    int parentHeight;

    if ((WindowStyleFlags & 0x80) && ParentWnd) {
        CXRect_lf* r = (CXRect_lf*)&ParentWnd->GetScreenRect();
        parentHeight = r->bottom - r->top;
    } else {
        parentHeight = (*g_ppCXWndManager)->ScreenHeight;   // 0x00809c34
    }

    CXRect_lf* rel1 = (CXRect_lf*)&GetRelativeRect();
    int newTop = ((rel1->top - rel1->bottom) + parentHeight) / 2;

    CXRect_lf* rel2 = (CXRect_lf*)&GetRelativeRect();
    MoveAndInvalidate(*(CXRect*)&(CXRect_lf(CXPoint_lf(0, newTop), // 0x00573600
                           CXSize_lf(rel2->right - rel2->left, rel2->bottom - rel2->top))));
}
#pragma optimize("", on)
