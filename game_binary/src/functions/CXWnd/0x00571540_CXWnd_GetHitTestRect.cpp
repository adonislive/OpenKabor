// 0x00571540 CXWnd::GetHitTestRect (Mac / PPC GetHitTestRect(int) const): the screen rect of one window piece -- 2 the client
// area, 3 / 4 / 5 the minimize / tile / close boxes, 6 the title bar, 7-11 the vertical scrollbar (the buttons, the thumb, the track
// above and below it), 12-16 the horizontal one, 17-28 the border frame's pieces; {0, 0, -1, -1} when the piece is absent or empty.

extern "C" __declspec(dllimport) int __stdcall MulDiv(int, int, int); // 0x005e31b4 MulDiv
namespace MulDivSecond { extern "C" __declspec(dllimport) int __stdcall MulDiv(int, int, int); } // 0x005e31b4 MulDiv, second declaration: the 2nd call in each case

struct CXRect_gcsr {
    int left, top, right, bottom; CXRect_gcsr() {} CXRect_gcsr(int x1, int y1, int x2, int y2) { left = x1; top = y1; right = x2; bottom = y2; }
    int Height() { return bottom - top; }   // 0x00571540
};

#include "CXWnd.h"
#include "CXWndDrawTemplate.h"
#include "CXSize.h"   // CXSize, which a call here returns

union SV_gcsr { const CButtonDrawTemplate* p; int v; };

#pragma optimize("t", on)
CXRect CXWnd::GetHitTestRect(int pieceIndex) const   // CXWnd vtable 0x005eaa94 slot 52
{
    const CTAFrameDraw* border;
    const CTAFrameDraw* titlebar;
    SV_gcsr S;
    CXRect_gcsr rc;
    rc = CXRect_gcsr(0, 0, -1, -1);




    CXRect_gcsr area1Rect, area7Rect, area10Rect, area4Rect, area0Rect, area2Rect, area6Rect;
    CXRect_gcsr area8Rect, area9Rect, area3Rect, area11Rect, area5Rect;

    border = GetBorderFrame(); // 0x00575020
    titlebar = GetTitlebarHeader(); // 0x00575040








    switch (pieceIndex) {
    case 2: {
        CXRect_gcsr* r = (CXRect_gcsr*)&GetInnerRect();
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        if (WindowStyleFlags & 4) {
            CXRect_gcsr* r2 = (CXRect_gcsr*)&GetHitTestRect(6);
            rc.top = r2->bottom;
        }
        if (WindowStyleFlags & 1) {
            CXRect_gcsr* r3 = (CXRect_gcsr*)&GetHitTestRect(7);
            rc.right = r3->left;
        }
        if (WindowStyleFlags & 2) {
            CXRect_gcsr* r4 = (CXRect_gcsr*)&GetHitTestRect(0xc);
            rc.bottom = r4->top;
        }
        break;
    }
    case 6: {
        if (!(WindowStyleFlags & 4)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetInnerRect();

        rc.right = r->right; rc.left = r->left; rc.top = r->top;
        rc.bottom = 0;

        // Left on purpose (measured): the title bar frame is read from titlebar's own stack slot (0x14 past border's)
        // through border's address. eqgame loads it straight into esi; written as titlebar the function is still 0xD4C bytes but
        // loads it into eax and moves it to esi, so its bytes differ.
        CTAFrameDraw* titlebarFrame = *(CTAFrameDraw**)((char*)&border + 0x14);
        if (titlebarFrame) {
            if (titlebarFrame->GetExtent() > 0)
                rc.bottom = titlebarFrame->GetExtent();
        }
        rc.bottom += rc.top;
        if ((int)titlebar < rc.bottom) goto check_empty; goto check_empty;
    }
    case 5: {
        S.p = GetCloseBoxTemplate(); // 0x00575060
        if (!S.p) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetInnerRect();
        rc.right = r->right - 7;
        rc.top = r->top + 1;
        rc.left = rc.right - S.p->GetSize().cx;
        rc.bottom = S.p->GetSize().cy + rc.top;
        break;
    }
    case 3: {
        S.p = GetMinimizeBoxTemplate(); // 0x00575080
        if (!S.p) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetInnerRect();
        rc.left = r->left;
        rc.top = r->top + 2;
        rc.left += 8;
        rc.right = S.p->GetSize().cx + rc.left;
        rc.bottom = S.p->GetSize().cy + rc.top;
        break;
    }
    case 4: {
        if (IsMinimized) break;
        if (!DrawTemplate) break;
        S.p = GetTileBoxTemplate(); // 0x005750a0
        if (!S.p) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetHitTestRect(5);
        rc.right = r->left;
        rc.top = r->top;
        rc.left = rc.right - S.p->GetSize().cx;
        rc.bottom = S.p->GetSize().cy + rc.top;
        break;
    }
    case 7: {
        if (IsMinimized) break;
        if (!DrawTemplate) break;
        if (!(WindowStyleFlags & 1)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetInnerRect();
        int t7 = r->top; rc.right = r->right;
        int B7 = r->bottom;
        if (WindowStyleFlags & 4) {
            CXRect_gcsr* r2 = (CXRect_gcsr*)&GetHitTestRect(6);
            t7 = r2->bottom;
        }
        rc.top = t7;
        int upButtonHeight = DrawTemplate->VScrollbar.UpButton.GetSize().cy;
        int half7 = (B7 - t7) / 2;
        if (upButtonHeight >= half7) upButtonHeight = half7;
        rc.left = rc.right - DrawTemplate->VScrollbar.UpButton.GetSize().cx;
        rc.bottom = upButtonHeight + t7;
        break;
    }
    case 8: {
        if (IsMinimized) break;
        if (!DrawTemplate) break;
        if (!(WindowStyleFlags & 1)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetInnerRect();
        int T8 = r->top; rc.right = r->right; rc.bottom = r->bottom;
        if (WindowStyleFlags & 2) {
            rc.bottom -= DrawTemplate->HScrollbar.DownButton.GetSize().cy;
        }
        S.v = DrawTemplate->VScrollbar.UpButton.GetSize().cy;
        int half8 = (rc.bottom - T8) / 2;
        if (S.v >= half8) S.v = half8;
        rc.left = rc.right - DrawTemplate->VScrollbar.UpButton.GetSize().cx;
        rc.top = rc.bottom - S.v;
        break;
    }
    case 9: {
        if (IsMinimized) break;
        if (!DrawTemplate) break;
        if (!(WindowStyleFlags & 1)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetHitTestRect(7);
        rc.left = r->left; rc.right = r->right; rc.top = r->bottom;
        CXRect below = GetHitTestRect(8);
        rc.bottom = below.top;
        CXRect_gcsr* r3 = (CXRect_gcsr*)&GetClientRect();
        int c9 = r3->bottom - r3->top;
        int contentHeight = VScrollMax + c9;
        int sv9 = rc.Height();   // 0x00571540
        if (contentHeight <= 0) {
            if (rc.Height() < 0xa) goto clamp_thumb;   // 0x00571540
            goto clamp_thumb;
        }
        sv9 = MulDiv(c9, sv9, contentHeight); // 0x005e31b4
    clamp_thumb:
        sv9 = rc.Height() < (sv9 < 0xa ? 0xa : sv9) ? rc.Height() : (sv9 < 0xa ? 0xa : sv9);   // 0x00571540
        int e9 = rc.Height() - sv9;   // 0x00571540
        if (e9 < 0) {
            rc.top = 0; rc.left = 0; rc.bottom = -1; rc.right = -1;
            break;
        }
        int ad9 = 0;
        if (VScrollMax > 0) ad9 = MulDivSecond::MulDiv(e9, VScrollPos, VScrollMax); // 0x005e31b4
        rc.top += ad9;
        rc.bottom = sv9 + rc.top;
        break;
    }
    case 10: {
        if (IsMinimized) break;
        if (!DrawTemplate) break;
        if (!(WindowStyleFlags & 1)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetHitTestRect(7);
        rc.left = r->left; rc.right = r->right; rc.top = r->bottom;
        CXRect_gcsr* r2 = (CXRect_gcsr*)&GetHitTestRect(9);
        rc.bottom = r2->top;
        break;
    }
    case 11: {
        if (IsMinimized) break;
        if (!DrawTemplate) break;
        if (!(WindowStyleFlags & 1)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetHitTestRect(9);
        rc.left = r->left; rc.right = r->right; rc.top = r->bottom;
        CXRect_gcsr* r2 = (CXRect_gcsr*)&GetHitTestRect(8);
        rc.bottom = r2->top;
        break;
    }
    case 12: {
        if (IsMinimized) break;
        if (!DrawTemplate) break;
        if (!(WindowStyleFlags & 2)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetInnerRect();
        rc.left = r->left;
        int rr = r->right;
        rc.bottom = r->bottom;
        S.v = DrawTemplate->HScrollbar.UpButton.GetSize().cx;
        int half = (rr - rc.left) / 2;
        if (S.v >= half) S.v = half;
        rc.top = rc.bottom - DrawTemplate->HScrollbar.UpButton.GetSize().cy;
        rc.right = S.v + rc.left;
        break;
    }
    case 13: {
        if (IsMinimized) break;
        if (!DrawTemplate) break;
        if (!(WindowStyleFlags & 2)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetInnerRect();
        int L = r->left;
        rc.right = r->right;
        rc.bottom = r->bottom;
        if (WindowStyleFlags & 1) {
            CXRect_gcsr* r2 = (CXRect_gcsr*)&GetHitTestRect(7);
            rc.right = r2->left;
        }
        S.v = DrawTemplate->HScrollbar.UpButton.GetSize().cx;
        int half = (rc.right - L) / 2;
        if (S.v >= half) S.v = half;
        rc.top = rc.bottom - DrawTemplate->HScrollbar.UpButton.GetSize().cy;
        rc.left = rc.right - S.v;
        break;
    }
    case 14: {
        if (IsMinimized) break;
        if (!(WindowStyleFlags & 2)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetHitTestRect(0xc);
        rc.top = r->top; rc.left = r->right; rc.bottom = r->bottom;
        CXRect right = GetHitTestRect(0xd);
        rc.right = right.left;
        CXRect_gcsr* r3 = (CXRect_gcsr*)&GetClientRect();
        int c14 = r3->right - r3->left;
        int e14 = rc.right - rc.left;
        S.v = rc.right - rc.left;
        int q14 = HScrollMax + c14;
        if (q14 > 0) S.v = MulDiv(c14, S.v, q14); // 0x005e31b4
        S.v = e14 < (S.v < 0xa ? 0xa : S.v) ? e14 : (S.v < 0xa ? 0xa : S.v);
        e14 = rc.right - S.v - rc.left;
        if (e14 < 0) {
            rc.top = 0; rc.left = 0; rc.bottom = -1; rc.right = -1;
            break;
        }
        int ad14 = 0;
        if (HScrollMax > 0) ad14 = MulDivSecond::MulDiv(e14, HScrollPos, HScrollMax); // 0x005e31b4
        rc.left += ad14;
        rc.right = S.v + rc.left;
        break;
    }
    case 15: {
        if (IsMinimized) break;
        if (!(WindowStyleFlags & 2)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetHitTestRect(0xc);
        rc.top = r->top; rc.left = r->right; rc.bottom = r->bottom;
        CXRect_gcsr* r2 = (CXRect_gcsr*)&GetHitTestRect(0xe);
        rc.right = r2->left;
        break;
    }
    case 16: {
        if (IsMinimized) break;
        if (!(WindowStyleFlags & 2)) break;
        CXRect_gcsr* r = (CXRect_gcsr*)&GetHitTestRect(0xe);
        rc.top = r->top; rc.left = r->right; rc.bottom = r->bottom;
        CXRect_gcsr* r2 = (CXRect_gcsr*)&GetHitTestRect(0xd);
        rc.right = r2->left;
        break;
    }
    case 18: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area1Rect, GetScreenRect(), 1);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 20: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area7Rect, GetScreenRect(), 7);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 17: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area10Rect, GetScreenRect(), 10);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 19: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area4Rect, GetScreenRect(), 4);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 21: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area0Rect, GetScreenRect(), 0);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 22: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area2Rect, GetScreenRect(), 2);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 24: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area6Rect, GetScreenRect(), 6);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 23: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area8Rect, GetScreenRect(), 8);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 25: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area9Rect, GetScreenRect(), 9);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 27: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area3Rect, GetScreenRect(), 3);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 28: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area5Rect, GetScreenRect(), 5);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    case 26: {
        if (IsMinimized) break;
        if (IsTiled) break;
        if (!border) break;
        CXRect_gcsr* r = (CXRect_gcsr*)(border->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetHitTestRect)((CXRect*)&area11Rect, GetScreenRect(), 11);   // 0x005a4fe0 by value, called in its out-pointer form; GetScreenRect 0x005751c0
        rc.left = r->left; rc.top = r->top; rc.right = r->right; rc.bottom = r->bottom;
        break;
    }
    }

check_empty:
    if (rc.right - rc.left <= 0 || rc.bottom - rc.top <= 0) {
        rc.left = 0; rc.top = 0; rc.right = -1; rc.bottom = -1;
    }
    return *(CXRect*)&rc;
}
