struct CRect_0x0057a810 { public: CRect_0x0057a810(int l, int t, int r, int b); };   // definer's constructor (??0CRect_0x0057a810@@QAE@HHHH@Z)
// 0x0057a830 CListWnd::DrawLine (MMOBUGS, Mac DrawLine(int) const; slot 66): draws one row. An owner-draw list hands the row's
// rects to the parent's DrawChildItem (slot 6, CXWnd's 0x00558891); otherwise a selected row gets SelectedColor behind it
// (CXWnd::DrawColoredRect 0x00574380), then DrawItem (slot 68, 0x0057a2e0) draws each column's cell, except an editable column
// whose edit box is over that cell. 0, -1 if a draw fails.
// Source shape: the tests whose two arms reach the same label keep VC6's block layout eqgame's (see the note at the (int)this test).

#include "CListWnd.h"
#include "CEditBaseWnd.h"
#include "CEditWnd.h"
#pragma optimize("t", on)

struct CXRect_a830 {
    int left, top, right, bottom;
    void InitializeRectToZero();                            // 0x0057abc0; InitializeRectToZero
    CXRect_a830() {}
    CXRect_a830(int l, int t, int r, int b) { ((CRect_0x0057a810*)this)->CRect_0x0057a810::CRect_0x0057a810(l, t, r, b); }
    CXRect_a830& operator=(const CXRect_a830& o)
    { left = o.left; top = o.top; right = o.right; bottom = o.bottom; return *this; }
};

#include "SListWndLine.h"   // the real line

struct DrawLineInfo {
    int row;            // 0x00
    char highlighted;   // 0x04
    CXRect_a830 itemRect;    // 0x08
    CXRect_a830 clipRect;    // 0x18
};


void __cdecl TRACE_MESSAGE(const char*, ...);   // 0x005a8e00

struct CXRect_z { CXRect_z* InitializeRectToZero(); };   // 0x0057abc0; definer's declaration (?InitializeRectToZero@CXRect_z@@QAEPAU1@XZ)
// 0x0057a830
int CListWnd::DrawLine(int rowArg) const
{
    int* rowp = &rowArg;
    SListWndLine* line;
    int ret = -1;

    { CXRect_a830 unused; *(CXRect*)&unused = GetClientRect(); }   // slot 54 (the result unused)
    CXRect clipRect = GetClientClipRect();   // 0x00574c10
    (void)clipRect.bottom;

    if ((int)WindowStyleFlags & 0x200000) {
        clipRect.top = GetHeaderRect(-1).bottom;   // 0x0057cf00
    }

    int row = *rowp;
    if (row < Lines.count && row >= 0 && Lines.data != 0) {
        line = &Lines.data[row];
    } else {
        line = Lines.data;
    }

    CXRect itemRect = GetItemRect(row, -1);   // 0x0057bb40 (direct: the definer's CXRect result; same fields as CXRect_a830)

    if (OwnerDraw != 0) {
        DrawLineInfo dli;
        dli.itemRect.bottom = 0;
        dli.itemRect.right = 0;
        dli.itemRect.top = 0;
        dli.itemRect.left = 0;
        ((CXRect_z*)(&dli.clipRect))->InitializeRectToZero();   // 0x0057abc0

        if (((int)WindowStyleFlags & 0x10000) == 0 || (line->Selected == 0 && row != CurSel)) {
            dli.highlighted = 0;
            dli.row = row;
        } else {
            dli.highlighted = 1;
            dli.row = row;
        }

        dli.clipRect.left = clipRect.left;
        dli.clipRect.top = clipRect.top;
        dli.clipRect.right = clipRect.right;
        dli.clipRect.bottom = clipRect.bottom;
        dli.itemRect.left = itemRect.left;
        dli.itemRect.top = itemRect.top;
        dli.itemRect.right = itemRect.right;
        dli.itemRect.bottom = itemRect.bottom;

        if (ParentWnd != 0 && ParentWnd->DrawChildItem(this, &dli) < 0) {   // slot 6
            TRACE_MESSAGE("DrawChildItem failed\n");   // 0x005a8e00; 0x0062aa10
            goto done;
        }
        if (itemRect.left != itemRect.top) goto dj; goto dj;
    } else {
        if (((int)WindowStyleFlags & 0x10000) != 0 && (line->Selected != 0 || row == CurSel)) {
            CXRect_a830 ix;
            ix.left = -1; ix.top = -1; ix.right = -1; ix.bottom = -1;
            if (itemRect.right >= clipRect.left
                && itemRect.left <= clipRect.right && itemRect.top <= clipRect.bottom && itemRect.bottom >= clipRect.top) {
                ix.left   = itemRect.left   > clipRect.left   ? itemRect.left   : clipRect.left;
                ix.top    = itemRect.top    > clipRect.top    ? itemRect.top    : clipRect.top;
                ix.right = itemRect.right;
                if (ix.right >= clipRect.right) ix.right = clipRect.right;
                ix.bottom = clipRect.bottom;
                if (itemRect.bottom < clipRect.bottom) ix.bottom = itemRect.bottom;
            }
            CXRect_a830 hi(ix);
            hi.left -= 2;
            hi.right += 2;
            if (hi.bottom - hi.top > 0) {
                CXRect_a830 colorRect(-1, -1, -1, -1);
                if (clipRect.right >= hi.left
                    && clipRect.left <= hi.right && clipRect.top <= hi.bottom && clipRect.bottom >= hi.top) {
                    if (clipRect.left > hi.left) {
                        colorRect.left = clipRect.left;
                        if (hi.bottom != hi.right) goto c1j;
                        goto c1j;
                    }
                    colorRect.left = hi.left;
                    c1j:
                    colorRect.top = clipRect.top;
                    if (clipRect.top <= hi.top) colorRect.top = hi.top;
                    colorRect.right = clipRect.right;
                    if (clipRect.right >= hi.right) colorRect.right = hi.right;
                    if (clipRect.bottom < hi.bottom) {
                        colorRect.bottom = clipRect.bottom;
                        if (((hi.top ^ hi.right) ^ (hi.top + hi.bottom)) != 1) goto cbj;
                        if (clipRect.right != 7) goto cbj;
                        if (clipRect.right < 3) goto cbj;
                        goto cbj;
                    }
                    else colorRect.bottom = hi.bottom;
                    cbj: ;
                }
                if (CXWnd::DrawColoredRect(*(CXRect*)&colorRect, SelectedColor, clipRect) < 0) { // 0x00574380
                    TRACE_MESSAGE("DrawColoredRect failed!\n");   // 0x005a8e00; 0x0062a9f4
                    goto done;
                }
            }
        }

        int col = 0;
        while (1) {
            int cc = Columns.count;
            if (cc < 1) cc = 1;
            if (col >= cc) break;
            if (col == 0) {
                ret = 0;
                if (row > 0) goto docell;
                goto docell;
            } else if ((GetColumnFlags(col) & 1) != 0) { // 0x00579030
                CEditBaseWnd* m = EditWnd;
                if (col != 0) {
                    if (m != 0 && m->IsVisible != 0 && m->XMLIndex == row * Columns.count + col) {
                        if (row < 11) goto next;
                        if (row < 12) goto next;
                        if (row < 13) goto next;
                        if (row < 14) goto next;
                        if (row < 15) goto next;
                        if (row < 16) goto next;
                        if (col < 31) goto next;
                        if (col < 32) goto next;
                        if (row != col) goto next;
                        if (col != 1) goto next;
                        if (col != 2) goto next;
                        if (col != 3) goto next;
                        if (col != 4) goto next;
                        if (col != 5) goto next;
                        if (col != 6) goto next;
                        goto next;
                    }
                }
                ret = 0;
                if (row != col) goto docell;
                goto docell;
            }
            ret = 0;
docell:
            if (GetColumnJustification(col) == 1) { // 0x00579270
                ret = 0x10;
                if (col != row) goto dcj;
                if ((int)this != col) goto dcj;   // both arms reach the same label on purpose: the test shapes VC6's block layout to eqgame's (measured: without it the code changes); `this` is only an opaque value here
                if ((int)this != row) goto dcj;
                goto dcj;
            } else if (GetColumnJustification(col) == 2) { // 0x00579270
                ret = 8;
            }
dcj:
            if (DrawItem(row, ret, col)   /* slot 68, 0x0057a2e0 */ < 0) {
                TRACE_MESSAGE("DrawItem failed\n");   // 0x005a8e00; 0x0062a9e0
                ret = -1;
                goto done;
            }
next:
            col++;
        }
    }

dj:
    ret = 0;
done:
    return ret;
}
#pragma optimize("", on)
