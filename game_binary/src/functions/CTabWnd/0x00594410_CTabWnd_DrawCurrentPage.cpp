#include "CXWnd.h"
#include "CTabWnd.h"
#include "CXRect.h"
#include "CTAFrameDraw.h"
#include "CTextureAnimation.h"
// 0x00594410 CTabWnd::DrawCurrentPage (Mac, MMOBUGS int DrawCurrentPage() const): draws the page border's pieces 12, 0 and 2-11
// (CTAFrameDraw::Draw 0x005a4f30) around the page client rect (GetPageClientRect 0x00593930), clipped to the client clip rect
// (0x00574c10), then piece 1 again across each tab other than the current one (between its rect's left and right, GetTabRect
// 0x00593780; CTAFrameDraw::GetPieceRect 0x005a5170); returns 0; Draw 0x00593d60 calls it





struct CXRect_dcp { int left, top, right, bottom; };   // a rect the getters fill in place (not zero-built)
#pragma optimize("s", off)
// 0x00594410
int CTabWnd::DrawCurrentPage() const
{
    CXRect_dcp content;
    (this->*(CXRect* (CTabWnd::*)(CXRect*) const)&CTabWnd::GetPageClientRect)((CXRect*)&content); // 0x00593930 by value, called in its out-pointer form
    CXRect clip = GetClientClipRect();   // 0x00574c10

    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 0xc);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 0);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 2);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 3);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 4);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 5);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 6);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 7);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 8);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 9);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 0xa);
    PageBorderTemplate->Draw(*(CXRect*)&content, clip, 0xb);

    CXRect_dcp activeRect;
    CXRect_dcp tabRect;
    (PageBorderTemplate->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int))&CTAFrameDraw::GetPieceRect)((CXRect*)&activeRect, *(this->*(CXRect* (CTabWnd::*)(CXRect*) const)&CTabWnd::GetPageClientRect)((CXRect*)&tabRect), 1); // 0x005a5170 (left on purpose: its by-value result lands in activeRect itself, as eqgame's code); 0x00593930
    CTextureAnimation& anim = *PageBorderTemplate->Pieces[1];

    int n = GetNumTabs();   // 0x00593740
    for (int i = 0; i < n; i++) {
        if (i == CurrentPage) continue;
        CXRect* tr = (this->*(CXRect* (CTabWnd::*)(CXRect*, int) const)&CTabWnd::GetTabRect)((CXRect*)&tabRect, i);   // 0x00593780; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
        int ll = tr->left;
        // left on purpose: this pinned read keeps eqgame's load order (a pointer-local read does not; tested)
        int rr = *(volatile int*)&tr->right;
        activeRect.right = rr;
        activeRect.left = ll;
        anim.Draw(*(CXRect*)&activeRect, GetClientClipRect(), -1, 0xff000000);   // 0x00596140, 0x00574c10
    }
    return 0;
}
#pragma optimize("", on)
