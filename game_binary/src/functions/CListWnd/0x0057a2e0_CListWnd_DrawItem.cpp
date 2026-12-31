// 0x0057a2e0 CListWnd::DrawItem (MMOBUGS, Mac DrawItem(int, int, int) const; slot 68): draws one cell -- its icon, then its text wrapped
// in the item rect, clipped; a hovered enabled line takes HighlightColor and column 0 tells the parent (WndNotification, slot 33, CXWnd's 0x00575470). 0 when
// the cell is clipped away, -1 if a draw fails
#include "CListWnd.h"

#pragma optimize("t", on)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
void __cdecl TRACE_MESSAGE(const char*, ...);  // 0x005a8e00

#include "CXStr.h"

struct CXRect_a2e0 {
    int Left, Top, Right, Bottom;
    CXRect_a2e0 Intersect(CXRect_a2e0 other) const;          // 0x00437651; operator& (struct return)
    CXRect_a2e0 isect(CXRect_a2e0 r) const;                     // operator& (inline expansion)
    // Source shape: the explicit field-wise operator= keeps the next struct-returning call's argument order, as eqgame has it
    CXRect_a2e0& operator=(const CXRect_a2e0& o)
    { Left = o.Left; Top = o.Top; Right = o.Right; Bottom = o.Bottom; return *this; }
};

struct CRect_0x0057a810 { public: CRect_0x0057a810(int l, int t, int r, int b); };   // definer's constructor (??0CRect_0x0057a810@@QAE@HHHH@Z)
inline CXRect_a2e0 CXRect_a2e0::isect(CXRect_a2e0 r) const
{
    CXRect_a2e0 res;
    ((CRect_0x0057a810*)(&res))->CRect_0x0057a810::CRect_0x0057a810(-1, -1, -1, -1);
    if (Right < r.Left) return res;
    if (Left > r.Right) return res;
    if (Top > r.Bottom) return res;
    if (Bottom < r.Top) return res;
    res.Left   = Left   > r.Left   ? Left   : r.Left;
    res.Top    = Top    > r.Top    ? Top    : r.Top;
    res.Right  = Right  < r.Right  ? Right  : r.Right;
    res.Bottom = Bottom < r.Bottom ? Bottom : r.Bottom;
    return res;
}

// vtable offset 0x84 = index 33 (WndNotification)

struct CXRect_and {   // definer's declaration (0x00437651_CXRect_operator_and.cpp; its fields)
    int Left;
    int Top;
    int Right;
    int Bottom;
    CXRect_and Intersect(CXRect_and other) const;   // 0x00437651
};
#include "CTextureFont.h"

#include "CXSize.h"



#include "CTextureAnimation.h"
// 0x0057a2e0
int CListWnd::DrawItem(int row, int drawFlags, int col) const   // 0x0057a2e0
{
    int color;
    int voff;
    int ret;
    CTextureAnimation* icon;



    ret = -1;
    CXRect ir0x = GetItemRect(row, -1);   // 0x0057bb40 (CListWnd.h; direct call, the result built in place as the original)
    CXRect_a2e0& ir0 = *(CXRect_a2e0*)&ir0x;
    CXRect clip = ((CXWnd*)this)->GetClientClipRect();   // 0x00574c10
    if ((WindowStyleFlags & 0x200000) != 0) {
        clip.top = (this->*(CXRect_a2e0 (CListWnd::*)(int) const)&CListWnd::GetHeaderRect)(-1).Bottom;   // 0x0057cf00 (CListWnd.h: explicit-pointer form; re-typed to the by-value result)
    }

    voff = 0;
    CXRect_a2e0 ir = ir0;
    ir = (this->*(CXRect_a2e0 (CListWnd::*)(int, int) const)&CListWnd::GetItemRect)(row, col);   // 0x0057bb40; cast kept on purpose (measured): without it the result type does not match (C2679)

    CXStr text = GetItemText(row, col);
    color = GetItemColor(row, col);

    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    int mx = mgr->AbsMouse.x;
    int my = mgr->AbsMouse.y;
    if (mx >= ir0.Left && mx < ir0.Right && my >= ir0.Top && my < ir0.Bottom &&
        (WindowStyleFlags & 0x10000) != 0) {
        
        if (IsLineEnabled(row) != 0) {
            color = HighlightColor;
        }
        if (col == 0 && ParentWnd != 0) {
            ParentWnd->WndNotification((CXWnd*)this, 0x14, (void*)row);   // slot 33 (CXWnd's 0x00575470); this as CXWnd* for its non-const parameter
        }
    }

    CXRect_a2e0 e1;
    e1.Left = -1;
    e1.Top = -1;
    e1.Right = -1;
    e1.Bottom = -1;
    if (ir.Right >= clip.left && ir.Left <= clip.right &&
        ir.Top <= clip.bottom && ir.Bottom >= clip.top) {
        e1.Left   = ir.Left   > clip.left   ? ir.Left   : clip.left;
        e1.Top    = ir.Top    > clip.top    ? ir.Top    : clip.top;
        e1.Right  = ir.Right  < clip.right  ? ir.Right  : clip.right;
        e1.Bottom = ir.Bottom < clip.bottom ? ir.Bottom : clip.bottom;
    }
    if (e1.Right - e1.Left == 0 && e1.Bottom - e1.Top == 0) {
        goto ret0;
    }
    if (e1.Right - e1.Left <= 0 || e1.Bottom - e1.Top <= 0) {
        goto ret0;
    }

    icon = (CTextureAnimation*)GetItemIcon(row, col);   // 0x00578f70; the cast while CTextureAnimation::Draw 0x00596140 is not const
    {

    if (icon != 0) {
        int dr = icon->Draw(*(CXRect*)&(ir), *(CXRect*)&(((CXRect_a2e0*)&clip)->isect(ir).isect(ir0)),
                                    -1, 0xff000000);
        if (dr < 0) {
            TRACE_MESSAGE("TextureAnimation::Draw failed\n");   // 0x005a8e00; 0x0062a9c0
            goto cleanup;
        }
        // Source shape: the size is copied whole into a local, as eqgame has it
        CXSize sz = icon->Size;


        ir.Left += sz.cx;
    }

    {
        if (FixedHeight != 0) {
            voff = (ir.Bottom - ir.Top - FontPointer->GetHeight()) / 2;   // 0x005a4930
        }
        {

            int dw = (FontPointer->*(int (CTextureFont::*)(CXStr, int, int, int, CXRect_and, int, int, int))(int (CTextureFont::*)(CXStr, int, int, int, CXRect, unsigned long, unsigned short, int) const)&CTextureFont::DrawWrappedText)(text, ir.Left, ir.Top + voff,   // 0x005a4970 (re-typed: the *(CXRect_a2e0*)&clip argument takes the definer's CXRect_and chain result)
                                        ((CXRect*)&ir)->Width(),   // 0x004187e6
                                        ((const CXRect_and*)&clip)->Intersect(*(CXRect_and*)&ir).Intersect(*(CXRect_and*)&ir0),   // 0x00437651 (2; the definer's struct)
                                        color, drawFlags | 1, 0);
            if (dw < 0) {
                TRACE_MESSAGE("DrawWrappedText failed\n");   // 0x005a8e00; 0x0062a9a8
            } else {
                ret = 0;
            }
        }
    }
    }

cleanup:
    return ret;
ret0:
    return 0;
}
