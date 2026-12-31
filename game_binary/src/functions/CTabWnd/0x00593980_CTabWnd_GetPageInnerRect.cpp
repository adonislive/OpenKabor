#include "CTabWnd.h"
#include "CTAFrameDraw.h"
#include "CTextureAnimation.h"
// 0x00593980 CTabWnd::GetPageInnerRect (Mac, MMOBUGS CXRect GetPageInnerRect() const; was ours, CalculateTabContentBounds): the page
// client rect (GetPageClientRect 0x00593930) less the page border: its left by piece 9's width, its top by piece 1's height, its right
// by piece 3's width, its bottom by piece 7's height

#pragma optimize("t", on)
CXRect CTabWnd::GetPageInnerRect() const   // 0x00593980
{
    CXSize tmp;
    CXRect contentRect = GetPageClientRect(); // 0x00593930

    CTAFrameDraw* p = PageBorderTemplate;

    tmp = p->Pieces[9]->Size;
    contentRect.left += tmp.cx;

    tmp = p->Pieces[1]->Size;
    contentRect.top += tmp.cy;

    tmp = p->Pieces[3]->Size;
    contentRect.right -= tmp.cx;

    tmp = p->Pieces[7]->Size;
    contentRect.bottom -= tmp.cy;

        return contentRect;
}
#pragma optimize("t", on)
