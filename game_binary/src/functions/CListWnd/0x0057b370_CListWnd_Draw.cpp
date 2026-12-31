#include "CTextureFont.h"
// 0x0057b370 CListWnd::Draw (MMOBUGS, Mac Draw() const; slot 3): draws the header (DrawHeader 0x0057ad80; the column separators
// too when they are sizable, 0x0057abd0), then each line from FirstVisibleLine until the client height is filled: a separator line
// (Data 0x40000000) by DrawSeparator 0x0057aca0, the others by DrawLine 0x0057a830. Then, with the mouse over a cell whose text is
// wider than the cell, draws that text in a box over the list (DrawColoredRect 0x00574380, DrawWrappedText 0x005a4a30).
// 0, -1 if a line fails.
#include "CListWnd.h"
#include "Interlocked.h"


struct CXRect_b370 { int left, top, right, bottom;
    int R() const { return right; }
};
__inline CXRect_b370 MK(int l, int t, int r, int b) { CXRect_b370 v; v.bottom = b; v.right = r; v.top = t; v.left = l; return v; }

#include "CXWnd.h"

__inline CXRect MKX(int l, int t, int r, int b) { CXRect v; v.bottom = b; v.right = r; v.top = t; v.left = l; return v; }   // MK with the header's CXRect, same store order

#include "CXStr.h"


void __cdecl TRACE_MESSAGE(const char*, ...);                                   // 0x005a8e00; TRACE_MESSAGE

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "SListWndLine.h"   // the real line




#pragma optimize("t", on)
// 0x0057b370
int CListWnd::Draw()
{
    int* result = (int*)0xffffffff;
    int rowIndex, colIndex;
    // Source shape: one struct holds the five rects, in eqgame's frame order
    struct { CXRect_b370 tmp, clientRect, rect, clipRect, itemRect; } f;

    // Left on purpose (measured): GetClientRect (vtable slot 54, +0xD8) is called with &f.clientRect as its hidden
    // result pointer, as eqgame does, so the member-pointer call reads the slot. Written `*(CXRect*)&f.clientRect = GetClientRect();`
    // the result goes through a temporary and is copied (864 -> 880 B); f's fields cannot be initialized by the call.
    (this->*(*(CXRect* (CXWnd::**)(CXRect*) const)(*(char**)this + 0xd8)))((CXRect*)&f.clientRect);   // slot 54
    int rl = f.clientRect.left + 1;
    f.rect.left = rl;
    int topv = f.clientRect.top;
    f.rect.top = topv;
    (this->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetClientClipRect)((CXRect*)&f.clipRect);   // 0x00574c10: the by-value result built in f.clipRect (the frame struct fixes its slot)
    CXStr itemText;
    f.itemRect.left = f.itemRect.top = f.itemRect.right = f.itemRect.bottom = 0;

    if (WindowStyleFlags & 0x200000) {
        DrawHeader();
        CXRect_b370* hr = (CXRect_b370*)(this->*(CXRect* (CListWnd::*)(CXRect*, int) const)&CListWnd::GetHeaderRect)((CXRect*)&f.tmp, -1);   // 0x0057cf00; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
        int hb = hr->bottom;
        topv += hb - hr->top;
        f.rect.top = topv;
        if (ColumnsSizable) {
            DrawColumnSeparators();
        }
    }

    int totalHeight = 0;
    int itemCount = Lines.count;
    int row = FirstVisibleLine;
    while (row < itemCount) {
        SListWndLine& item = Lines[row];
        if (item.Data == 0x40000000) {
            DrawSeparator(row);
        } else {
            if (DrawLine(row) < 0) {
                TRACE_MESSAGE("DrawLine failed\n");   // 0x005a8e00; 0x0062aa28
                goto cleanup;
            }
        }
        if (row != FirstVisibleLine) {
            totalHeight += GetItemHeight(row);
        }
        if (totalHeight > f.clientRect.bottom - f.rect.top) break;
        ++row;
    }

    {
        CXWndManager* mm = *g_ppCXWndManager;   // 0x00809c34
        int mx = mm->AbsMouse.x;
        int my = mm->AbsMouse.y;
        if (mx >= f.rect.left && mx < f.clientRect.right &&
            my >= f.rect.top && my < f.clientRect.bottom)
        {
        mx = *(volatile int*)&mm->AbsMouse.x;
        if (mx >= f.clipRect.left && mx < f.clipRect.right &&
            my >= f.clipRect.top && my < f.clipRect.bottom) {
            const CXPoint* mp = &mm->AbsMouse;
            GetItemAtPoint(*mp, &rowIndex, &colIndex);   // 0x0057bd70
            itemText = GetItemText(rowIndex, colIndex);   // 0x00578ed0; CXStr::operator=(const CXStr&) 0x00576140
            CXRect_b370* pr = (this->*(CXRect_b370* (CListWnd::*)(CXRect_b370*, int, int))(CXRect (CListWnd::*)(int, int) const)&CListWnd::GetItemRect)(&f.tmp, rowIndex, colIndex);   // 0x0057bb40 (CListWnd.h: by-value CXRect; the caller's hidden-pointer form kept)
            int il = pr->left; int it = pr->top; int ir = pr->right; int ib = pr->bottom;
            f.itemRect.bottom = ib;
            f.itemRect.top = it;
            f.itemRect.left = il;
            f.itemRect.right = ir;
            int te = FontPointer->GetTextExtent(itemText);   // 0x005a48b0
            if (te > f.itemRect.R() - il) {
                int ibv = ((volatile CXRect_b370*)&f.itemRect)->bottom;
                f.rect.right = ((volatile CXRect_b370*)&f.itemRect)->right;
                f.rect.bottom = ibv;
                f.rect.left = il;
                int itop = f.itemRect.top;
                int width = FontPointer->GetTextExtent(itemText);   // 0x005a48b0
                int height = FontPointer->GetHeight();
                width += ((volatile CXRect_b370*)&f.itemRect)->left;
                f.rect.bottom = itop + height;
                CXWnd::DrawColoredRect(MKX(f.rect.left, itop, width, f.rect.bottom), 0xc8000080, MKX(f.rect.left, itop, width, f.rect.bottom)); // 0x00574380
                (FontPointer->*(int (CTextureFont::*)(CXStr, CXRect_b370, CXRect_b370, int, int, int))(int (CTextureFont::*)(CXStr, CXRect, CXRect, unsigned long, unsigned short, int) const)&CTextureFont::DrawWrappedText)(itemText, MK(f.rect.left, itop, width, f.rect.bottom), MK(f.rect.left, itop, width, f.rect.bottom), -1, 1, 0);   // 0x005a4a30 (definer's struct names; the caller's CXRect_b370 arguments kept)
            }
        }
        }
    }

    result = 0;
cleanup:
    return (int)result;
}
#pragma optimize("", on)
