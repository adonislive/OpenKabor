// 0x00593f80 CTabWnd::DrawTab (Mac, MMOBUGS int DrawTab(int) const): draws tab index: its rect (GetTabRect 0x00593780) and inner rect
// (GetTabInnerRect 0x00593890), each clipped to the client clip rect (0x00574c10); the current tab (GetCurrentTabIndex 0x00593750)
// takes its page's (GetPageFromTabIndex 0x00593ec0) active text colour and icon, the others the normal ones, two pixels lower and
// shortened by the page border's piece 7; then the tab border (CTAFrameDraw::Draw 0x005a4ec0), the icon at the inner rect's top-left
// (CTextureAnimation::Draw 0x00596140) and the tab text (CPageWnd::GetTabText 0x005943d0, CTextureFont::DrawWrappedText 0x005a4970);
// returns 0; Draw 0x00593d60 draws each tab with it
// Source shape: Int1 / Int2 write out CXRect::operator& 0x00437651's clip, with the clip rect taken by value, as eqgame's code has it
#pragma optimize("t", on)
struct CXRect_dt { int left, top, right, bottom; };   // a rect filled / clipped in place (not zero-built)

#include "CXStr.h"
#include "CXRect.h"
#include "CXWnd.h"
#include "CTabWnd.h"
#include "CPageWnd.h"
#include "CTAFrameDraw.h"
#include "CTextureAnimation.h"

__forceinline CXSize SizeOf(CTextureAnimation* a) { return a->Size; }   // left on purpose: each read is its own copy, as eqgame reads it
__forceinline CXRect MkR(int l, int t, int r, int b) { CXRect x; x.left = l; x.top = t; x.right = r; x.bottom = b; return x; }

// The tab text's length test reads the string through this plain form (left on purpose, tested: CXStr's inline
// copy constructor makes the compiler merge Int1's four clip branches; the font call below takes the real CXStr).
struct CXStr_tt {
    int rep;
    CXStr_tt(const CXStr_tt& o);
    ~CXStr_tt() { if (rep != 0) ((CXStr*)this)->FreeRep(rep); } // 0x00575dc0
    int Length() const { return rep != 0 ? *(int*)(rep + 8) : 0; }
};
CXStr_tt::CXStr_tt(const CXStr_tt& o) { rep = o.rep; }

#include "CTextureFont.h"

struct CRect_0x0057a810 { public: CRect_0x0057a810(int l, int t, int r, int b); };   // definer's constructor (??0CRect_0x0057a810@@QAE@HHHH@Z)
// Int1: the tab rect clipped to o, written into rectA (a (-1, -1, -1, -1) rect when they do not meet); returns its bottom.
// The `if (...) goto x; goto x;` lines are zero-byte devices left on purpose: they set eqgame's register choice.
__forceinline int Int1(const void* t, CXRect_dt& rectA, CXRect_dt& tabRect, CXRect o)
{
    int bb;
    CXRect_dt d1; ((CRect_0x0057a810*)(&d1))->CRect_0x0057a810::CRect_0x0057a810(-1, -1, -1, -1);
    if (tabRect.right < o.left)  { rectA.left = d1.left; rectA.top = d1.top; rectA.right = d1.right; rectA.bottom = d1.bottom; bb = d1.bottom; }
    else if (tabRect.left > o.right)   { rectA.left = d1.left; rectA.top = d1.top; rectA.right = d1.right; rectA.bottom = d1.bottom; bb = d1.bottom; }
    else if (tabRect.top > o.bottom)    { rectA.left = d1.left; rectA.top = d1.top; rectA.right = d1.right; rectA.bottom = d1.bottom; bb = d1.bottom; }
    else if (tabRect.bottom < o.top) { rectA.left = d1.left; rectA.top = d1.top; rectA.right = d1.right; rectA.bottom = d1.bottom; bb = d1.bottom; }
    else {
    CXRect_dt res;
    if (tabRect.left <= o.left) { if (((int)t ^ o.right) != o.left) goto lj; goto lj; } else o.left = tabRect.left;
  lj: res.left = o.left;
    if (tabRect.top <= o.top) { if (tabRect.left != 1) goto tj; goto tj; } else o.top = tabRect.top;
  tj: res.top = o.top;
    res.right  = tabRect.right  < o.right  ? tabRect.right  : o.right;
    if (tabRect.bottom < o.bottom) bb = tabRect.bottom; else bb = o.bottom;
    rectA.left = res.left; rectA.top = res.top; rectA.right = res.right;
    }
 j1:
    rectA.bottom = bb;
    return bb;
}

// Int2: the inner rect clipped to o in the same form, written into rectB; its third test reads o.bottom again, as eqgame reloads it.
__forceinline void Int2(CXRect_dt& rectB, CXRect_dt& contentRect, CXRect o, CXRect_dt& cb)
{
    CXRect_dt d2; ((CRect_0x0057a810*)(&d2))->CRect_0x0057a810::CRect_0x0057a810(-1, -1, -1, -1);
    if (contentRect.right < o.left)  { rectB.top = d2.top; rectB.right = d2.right; rectB.left = d2.left; rectB.bottom = d2.bottom; if (o.right != 1) return; return; }
    if (contentRect.left > o.right)   { rectB.top = d2.top; rectB.right = d2.right; rectB.left = d2.left; rectB.bottom = d2.bottom; return; }
    if (contentRect.top > o.bottom)    { rectB.top = d2.top; rectB.right = d2.right; rectB.left = d2.left; rectB.bottom = d2.bottom; return; }
    if (contentRect.bottom < o.top) { rectB.top = d2.top; rectB.right = d2.right; rectB.left = d2.left; rectB.bottom = d2.bottom; return; }
    CXRect_dt res;
    if (contentRect.left <= o.left) { if (contentRect.left != 1) goto Llj; goto Llj; } else o.left = contentRect.left;
  Llj:
    if (contentRect.top > o.top) { res.top = contentRect.top; if (contentRect.left != 1) goto Ltj; goto Ltj; } else res.top = o.top;
  Ltj:
    res.right = contentRect.right; if (contentRect.right >= o.right) res.right = o.right;
    if (contentRect.bottom < o.bottom) { res.bottom = contentRect.bottom; if (res.top != res.right) goto Lbj; goto Lbj; } else res.bottom = o.bottom;
  Lbj:
    rectB.bottom = res.bottom; rectB.top = res.top; rectB.right = res.right; rectB.left = o.left;
}

int CTabWnd::DrawTab(int index) const   // 0x00593f80
{
    CXRect_dt tabRect;
    const CTabWnd* self = this;
    (self->*(CXRect* (CTabWnd::*)(CXRect*, int) const)&CTabWnd::GetTabRect)((CXRect*)&tabRect, index); // 0x00593780 by value, called in its out-pointer form

    CXRect_dt rectA;
    int bb;
    bb = Int1(this, rectA, tabRect, GetClientClipRect());   // 0x00574c10

    CXRect_dt contentRect;
    (this->*(CXRect* (CTabWnd::*)(CXRect*, int) const)&CTabWnd::GetTabInnerRect)((CXRect*)&contentRect, index); // 0x00593890 by value, called in its out-pointer form

    CXRect_dt clipBuf2;
    CXRect_dt rectB;
    Int2(rectB, contentRect, GetClientClipRect(), clipBuf2);   // 0x00574c10

    CPageWnd* page = (CPageWnd*)self->GetPageFromTabIndex(index);   // 0x00593ec0
    int savePage;
    savePage = (int)page;
    int flag;
    if (index == self->GetCurrentTabIndex()) {   // 0x00593750
        flag = page->TabTextActiveColor;
        page = (CPageWnd*)page->TabIconActive;   // left on purpose: the icon rides in page's register, as eqgame's code
    } else {
        flag = page->TabTextColor;
        page = (CPageWnd*)page->TabIcon;   // (the same)
        tabRect.top += 2;
        tabRect.bottom += 2;
        contentRect.top += 2;
        contentRect.bottom += 2;
        int pb1 = SizeOf(self->PageBorderTemplate->Pieces[7]).cy;
        int pb2 = SizeOf(self->PageBorderTemplate->Pieces[7]).cy;
        if ((int)self->PageBorderTemplate->Pieces[7] < pb2) {
            rectA.bottom -= pb1;
            rectB.bottom -= pb2;
            self->TabBorderTemplate->Draw(*(CXRect*)&tabRect, MkR(rectA.left, rectA.top, rectA.right, rectA.bottom));
            goto Lanim;
        }
        rectA.bottom -= pb1;
        rectB.bottom -= pb2;
    }

    self->TabBorderTemplate->Draw(*(CXRect*)&tabRect, MkR(rectA.left, rectA.top, rectA.right, rectA.bottom));
  Lanim:
    CTextureAnimation* anim = (CTextureAnimation*)page;

    if (anim != 0) {
        rectA = contentRect;
        rectA.bottom = rectA.top + SizeOf(anim).cy;
        rectA.right = rectA.left + SizeOf(anim).cx;
        anim->Draw(*(CXRect*)&rectA, *(CXRect*)&rectB, -1, 0xff000000);   // 0x00596140
        contentRect.left += SizeOf(anim).cx;
        rectB.left += SizeOf(anim).cy;
    }

    page = (CPageWnd*)savePage;
    char has = (char)((page->*(CXStr_tt (CPageWnd::*)() const)&CPageWnd::GetTabText)().Length() != 0);   // 0x005943d0; cast kept on purpose (measured): without it the header's CXStr has no Length member (C2039)

    if (has) {
        ((CTextureFont*)self->FontPointer)->DrawWrappedText(page->GetTabText(), contentRect.left, contentRect.top,
                              ((CXRect*)&contentRect)->Width(), *(CXRect*)&rectB, flag, 0x15, 0);   // 0x005a4970; CXRect::Width 0x004187e6
    }
    return 0;
}
#pragma optimize("", on)
