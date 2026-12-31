#include "CXWnd.h"
// 0x0059e9e0 CXWndManager::HandleMouseMove (Mac, MMOBUGS EQClasses.h:5098 int HandleMouseMove(CXPoint)): moves the mouse (by the point while
// the mouse is relative, else to it), counts the cursor passing the screen edges and keeps it on the screen; in the normal modes tells
// the hovered windows, old and new, and the active window (CXWnd's HitTest 0x00571360, SetMouseOver 0x005756d0 and
// HandleMouseMove 0x00575500); in the drag modes moves (1), scrolls (0xE, 0x11) or resizes (2-9) the active window

#include "CXPoint.h"
#include "CXSize.h"
inline int RectTopMinusBottom(const CXRect* r) { return r->top - r->bottom; }   // the slider's track length, as this function computes it (an inline helper on the returned rect)
inline int RectLeftMinusRight(const CXRect* r) { return r->left - r->right; }
#include "CXWndManager.h"
struct CXRect_raw {   // a rect filled in place or field by field (not zero-built)
    int left, top, right, bottom;
    operator CXRect&() { return *(CXRect*)this; }
};
struct CXPoint_raw {   // a point filled field by field (not zero-built)
    int x, y;
    operator CXPoint&() { return *(CXPoint*)this; }
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);   // 0x005e3118 GetTickCount

#pragma optimize("t", on)
int CXWndManager::HandleMouseMove(CXPoint pt)   // 0x0059e9e0
{
    int deltaX = 0, deltaY = 0, cursorX, cursorY;
    int px, py;  CXPoint_raw p;   // Source shape: one point p for the whole function
    int type1;  CXRect_raw r;   // one rect r for the whole function: the slider and drag blocks share it

    { CXPoint_raw ty0;   // ty0 (its address goes to HitTest 0x00571360) lives to the end of the hover block
    if (MouseIsRelative != 0) {
        px = AbsMouse.x;
        py = AbsMouse.y;
        deltaX = pt.x;
        deltaY = pt.y;
        if (MouseIsRelative == 0) { px = 1; py = 1; }
        px = px + deltaX;
        py = py + deltaY;
        cursorX = px;
        cursorY = py;
        if (px < 2) goto L_j;
        if (py < 2) goto L_j;
        if (px < 3) goto L_j;
        if (py < 3) goto L_j;
        goto L_j;
    } else {
        CXPoint* ptp = &pt; cursorX = ptp->x;
        CXPoint* pty = &pt; cursorY = pty->y + (pty->x - pt.x);   // Source shape: (pty->x - pt.x) is 0; the term keeps eqgame's code
        py = cursorY + (pty->x - pt.x);   // Source shape: the same zero term, so py starts as a copy of cursorY
        *(CXPoint*)&p = AbsMouse;
        px = pt.x - p.x;
        ty0.x = cursorX;     // stored between the x subtraction and the pt.x store, as in eqgame
        pt.x = px;
        py -= p.y;
        pt.y = py;
        deltaX = px;
        deltaY = py;
    }
L_j:
    CXPoint* pp = &AbsMouse;
    pp->x = cursorX;
    pp->y = cursorY;

        if (deltaX == 0 && deltaY == 0) { if (px < -0x41) goto L_rz; if (px < 2) goto L_rz; if (px < 3) goto L_rz; if (py < -0x41) goto L_rz; goto L_rz; }   // Source shape: nothing moved: every branch goes to the final return L_rz; the compares keep eqgame's code
        DragPos.x = AbsMouse.x; DragPos.y = AbsMouse.y;
        if (deltaX != 0 || deltaY != 0) {
            LastMouseMoveTime = GetTickCount(); // 0x005e3118
            if (deltaX < 0) {
                int zz1 = 0;   // Source shape: unused; it keeps eqgame's code
                EdgeHitCounts = EdgeHitCounts & 0xf3;
                if (cursorX < 0) {
                    int n = (EdgeHitCounts & 3) + 1;
                    if (n <= 3) { if (EdgeHitCounts < 0x41) goto L_b1; if (EdgeHitCounts < 0x42) goto L_b1; if (EdgeHitCounts < 4) goto L_b1; goto L_b1; }
                    else n = 3;
L_b1:
                    EdgeHitCounts = EdgeHitCounts | (char)n;
                }
            }
            if (deltaX > 0) {
                unsigned char v = EdgeHitCounts & 0xfc;
                EdgeHitCounts = v;
                if (cursorX > ScreenWidth) {
                    int s2 = v >> 2;
                    int t = s2;
                    int u = t & 3;
                    int w = u;
                    int w2 = w;
                    int n = w2 + 1;
                    if (w2 + 1 <= 3) { if (cursorY < -0x41) goto L_d2; goto L_d2; }   // Source shape: both branches go to L_d2; the compare keeps eqgame's code
                    else n = 3;
L_d2:
                    EdgeHitCounts = ((char)n << 2) | v;
                }
            }
        }
        if (pt.y < 0) {
            unsigned char v = EdgeHitCounts & 0x3f;
            EdgeHitCounts = v;
            if (cursorY < 0) {
                int w2 = (v >> 4) & 3;
                int n = w2 + 1; if (w2 + 1 > 3) n = 3;
                EdgeHitCounts = ((char)n << 4) | v;
            }
        }
        if (pt.y > 0) {
            EdgeHitCounts = EdgeHitCounts & 0xcf;
            if (cursorY > ScreenHeight) {
                int n = (EdgeHitCounts >> 6) + 1;
                if (n > 3) n = 3;
                EdgeHitCounts = ((char)n << 6) | EdgeHitCounts;
            }
        }

        int clampedX = ((cursorX < 0) - 1) & cursorX;
        if (ScreenWidth < clampedX) clampedX = ScreenWidth;
        pp->x = clampedX;
        int clampedY = ((cursorY < 0) - 1) & cursorY;
        if (ScreenHeight < clampedY) clampedY = ScreenHeight;
        pp->y = clampedY;

        if (CursorMode == 0) goto L_in5c;
        else if (CursorMode != 0x14) goto L_skip5c;
L_in5c:
        {

            // ty0 is declared in the block at the top of the function
            ty0.x = 0x1d;
            type1 = 0x1d;
            CXWnd* prevOver = Hovered;
            CXWnd* found = FindWnd(AbsMouse, &type1);   // 0x005a0530
            Hovered = found;
            if (prevOver != 0 && prevOver != found && (pt.x != 0 || pt.y != 0)) {
                prevOver->HitTest(AbsMouse, &ty0.x);
                prevOver->SetMouseOver(0); // 0x005756d0
                prevOver->HandleMouseMove(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | (ty0.x << 16));
            }
            if (found != 0 && (pt.x != 0 || pt.y != 0)) {
                found->SetMouseOver(1); // 0x005756d0
                found->HandleMouseMove(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | (type1 << 16));
            }
            if (found != ActiveWnd && ActiveWnd != 0 && (pt.x != 0 || pt.y != 0)) {
                ActiveWnd->HitTest(AbsMouse, &type1);
                ActiveWnd->SetMouseOver(type1 == 2); // 0x005756d0
                ActiveWnd->HandleMouseMove(AbsMouse.x, AbsMouse.y, GetKeyboardFlags() | (type1 << 16));
            }
        }
L_skip5c: ;
    }   // the block holding ty0 ends before the slider blocks

        if (CursorMode == 1 && ActiveWnd) {
            *(CXPoint*)&p = AbsMouse;
            CXPoint q = DragPoint;
            (ActiveWnd->*(int (CXWnd::*)(int, int))&CXWnd::Move)(p.x - q.x, p.y - q.y);   // 0x00573560 with the two ints on purpose: Move(CXPoint(p.x - q.x, p.y - q.y)) builds a temporary point and changes the code (measured)
        }

        // Left on purpose (measured): the eight ActiveWnd->GetHitTestRect calls below (vtable slot 52, +0xD0) pass this
        // function's own rects (r, a, w, u) as the hidden result pointer, as eqgame does, so the member-pointer calls read the slot.
        // Written `*(CXRect*)&r = ActiveWnd->GetHitTestRect(7)`, `&ActiveWnd->GetHitTestRect(8)` and so on, the results go through
        // compiler temporaries (2016 -> 2048 B).
        if (CursorMode == 0xe && ActiveWnd) {
            pt = AbsMouse;
            int numer = pt.y;
            pt = DragPoint;
            numer -= pt.y;
            
            (ActiveWnd->*(*(CXRect* (CXWnd::**)(CXRect*, int) const)(*(char**)ActiveWnd + 0xd0)))((CXRect*)&r, 7);
            int b = r.bottom + 1;
            CXRect_raw a;
            CXRect* p = (ActiveWnd->*(*(CXRect* (CXWnd::**)(CXRect*, int) const)(*(char**)ActiveWnd + 0xd0)))((CXRect*)&a, 8);
            r.left = p->left; r.top = p->top; r.right = p->right; r.bottom = p->bottom;
            int e = r.top - 1;
            if (RectTopMinusBottom((ActiveWnd->*(*(CXRect* (CXWnd::**)(CXRect*, int) const)(*(char**)ActiveWnd + 0xd0)))((CXRect*)&a, 9)) - b + e < 0) return 0;

            CXRect_raw w;
            a.left = RectTopMinusBottom((ActiveWnd->*(*(CXRect* (CXWnd::**)(CXRect*, int) const)(*(char**)ActiveWnd + 0xd0)))((CXRect*)&w, 9)) - b + e;
            if (a.left == 0) return 0;
            if (a.left == 0) numer = 1;
            numer = numer - b;
            CXWnd* wq = ActiveWnd;
            wq->OnVScroll(4, (int)((double)numer / a.left * wq->VScrollMax));
        }

        if (CursorMode == 0x11 && ActiveWnd) {
            pt = AbsMouse;
            int numer = pt.x;
            pt = DragPoint;
            numer -= pt.x;
            
            (ActiveWnd->*(*(CXRect* (CXWnd::**)(CXRect*, int) const)(*(char**)ActiveWnd + 0xd0)))((CXRect*)&r, 0xc);
            int b = r.right + 1;
            CXRect_raw a;
            CXRect* p = (ActiveWnd->*(*(CXRect* (CXWnd::**)(CXRect*, int) const)(*(char**)ActiveWnd + 0xd0)))((CXRect*)&a, 0xd);
            r.left = p->left; r.top = p->top; r.right = p->right; r.bottom = p->bottom;
            int e = r.left - 1;
            if (RectLeftMinusRight((ActiveWnd->*(*(CXRect* (CXWnd::**)(CXRect*, int) const)(*(char**)ActiveWnd + 0xd0)))((CXRect*)&a, 0xe)) - b + e < 0) return 0;
            CXRect_raw u;
            u.left = RectLeftMinusRight((ActiveWnd->*(*(CXRect* (CXWnd::**)(CXRect*, int) const)(*(char**)ActiveWnd + 0xd0)))((CXRect*)&u, 0xe)) - b + e;
            if (u.left == 0) return 0;
            if (u.left == 0) numer = 1;
            numer = numer - b;
            CXWnd* wq = ActiveWnd;
            wq->OnHScroll(4, (int)((double)numer / u.left * wq->HScrollMax));
        }

        {
        if (CursorMode == 3 && ActiveWnd) {
            (ActiveWnd->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)&r); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            CXPoint p = AbsMouse;
            CXPoint q = DragPoint;
            CXRect_raw out; out.top = p.y - q.y; out.left = r.left; out.right = r.right; out.bottom = r.bottom;
            ActiveWnd->MoveAndInvalidate(out); // 0x00573600
        }

        if (CursorMode == 5 && ActiveWnd) {
            (ActiveWnd->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)&r); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            CXPoint p = AbsMouse;
            CXPoint q = DragPoint;
            CXRect_raw out; out.bottom = p.y - q.y; out.left = r.left; out.top = r.top; out.right = r.right;
            ActiveWnd->MoveAndInvalidate(out); // 0x00573600
        }

        if (CursorMode == 2 && ActiveWnd) {
            (ActiveWnd->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)&r); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            CXPoint p = AbsMouse;
            CXPoint q = DragPoint;
            CXRect_raw out; out.left = p.x - q.x; out.top = r.top; out.right = r.right; out.bottom = r.bottom;
            ActiveWnd->MoveAndInvalidate(out); // 0x00573600
        }

        if (CursorMode == 4 && ActiveWnd) {
            (ActiveWnd->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)&r); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            CXPoint p = AbsMouse;
            CXPoint q = DragPoint;
            CXRect_raw out; out.right = p.x - q.x; out.left = r.left; out.top = r.top; out.bottom = r.bottom;
            ActiveWnd->MoveAndInvalidate(out); // 0x00573600
        }

        if (CursorMode == 6 && ActiveWnd) {
            (ActiveWnd->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)&r); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            CXPoint p = AbsMouse;
            CXSize mm; ActiveWnd->GetMinSize(&mm);   // slot 55
            CXPoint q = DragPoint;
            int nx = p.x - q.x;
            int ny = p.y - q.y;
            CXRect_raw out; out.right = r.right; out.bottom = r.bottom;
            if (out.right - nx < mm.cx) nx = out.right - mm.cx;
            if (out.bottom - ny < mm.cy) ny = out.bottom - mm.cy;
            out.left = nx; out.top = ny;
            ActiveWnd->MoveAndInvalidate(out); // 0x00573600
        }

        if (CursorMode == 7 && ActiveWnd) {
            (ActiveWnd->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)&r); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            CXPoint p = AbsMouse;
            CXSize mm; ActiveWnd->GetMinSize(&mm);   // slot 55
            CXPoint q = DragPoint;
            p.x -= q.x;
            int ny = p.y - q.y;
            CXRect_raw out; out.bottom = r.bottom;
            int outX = p.x;
            int x1 = r.left;
            if (p.x - x1 < mm.cx) outX = mm.cx + x1;
            if (out.bottom - ny < mm.cy) ny = out.bottom - mm.cy;
            out.left = x1; out.top = ny; out.right = outX;
            ActiveWnd->MoveAndInvalidate(out); // 0x00573600
        }

        if (CursorMode == 8 && ActiveWnd) {
            (ActiveWnd->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)&r); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            CXPoint p = AbsMouse;
            CXSize mm; ActiveWnd->GetMinSize(&mm);   // slot 55
            CXPoint q = DragPoint;
            int ny = p.y - q.y;
            CXRect_raw out; out.right = r.right; out.top = r.top; out.left = p.x - q.x; out.bottom = ny;
            if (out.right - out.left < mm.cx) out.left = out.right - mm.cx;
            if (ny - out.top < mm.cy) out.bottom = out.top + mm.cy;
            ActiveWnd->MoveAndInvalidate(out); // 0x00573600
        }

        if (CursorMode == 9 && ActiveWnd) {
            (ActiveWnd->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)&r); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            CXPoint p = AbsMouse;
            CXSize mm; ActiveWnd->GetMinSize(&mm);   // slot 55
            CXPoint q = DragPoint;
            CXRect_raw out; out.left = r.left; out.top = r.top;
            p.x -= q.x;
            int ny = p.y - q.y;
            out.right = p.x; out.bottom = ny;
            if (p.x - out.left < mm.cx) out.right = mm.cx + out.left;
            if (ny - out.top < mm.cy) out.bottom = mm.cy + out.top;
            ActiveWnd->MoveAndInvalidate(out); // 0x00573600
        }
        }
L_rz:   // the final return
    return 0;
}
#pragma optimize("", on)
