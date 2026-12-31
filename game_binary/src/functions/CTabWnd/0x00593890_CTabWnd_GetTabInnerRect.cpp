#include "CTabWnd.h"
#include "CTAFrameDraw.h"
#include "CTextureAnimation.h"
#pragma optimize("t", on)
// 0x00593890 CTabWnd::GetTabInnerRect (Mac, MMOBUGS CXRect GetTabInnerRect(int) const; was ours, CalculateTabContentRect): the tab's
// rect (GetTabRect 0x00593780) less the tab border when the index is in bounds (IndexInBounds 0x00593e90): its top by piece 1's
// height, its left by piece 10's width, its right by piece 4's width

CXRect CTabWnd::GetTabInnerRect(int tabIndex) const   // 0x00593890
{
    CXSize tmp;
    CXRect tabRect = GetTabRect(tabIndex); // 0x00593780
    if ((char)IndexInBounds(tabIndex) != 0) {   // 0x00593e90 (eqgame tests its low byte)
        CTAFrameDraw* fd = TabBorderTemplate;
        tmp = fd->Pieces[1]->Size;
        tabRect.top += tmp.cy;
        tmp = fd->Pieces[10]->Size;
        tabRect.left += tmp.cx;
        tmp = fd->Pieces[4]->Size;
        tabRect.right -= tmp.cx;
    }
        return tabRect;
}

#pragma optimize("t", on)
