#include "CTabWnd.h"
#include "CTAFrameDraw.h"
#include "CTextureAnimation.h"
// 0x00593780 CTabWnd::GetTabRect (Mac, MMOBUGS CXRect GetTabRect(int) const; was ours, CalculateTabRectangle): tab tabIndex's rect:
// the page client rect's width (GetPageClientRect 0x00593930) less the tab border's pieces 0 and 2, shared out among the tabs
// (GetNumTabs 0x00593740); the tab's share, TabHeight high at the client rect's top, moved right by the page client rect's left and
// the page border's piece 0; (-1, -1, -1, -1) when the index is out of bounds (IndexInBounds 0x00593e90)

#pragma optimize("t", on)
CXRect CTabWnd::GetTabRect(int tabIndex) const   // 0x00593780
{
    CXRect tabRect;
    CXSize tmp;

    tabRect.left = -1;
    tabRect.top = -1;
    tabRect.right = -1;
    tabRect.bottom = -1;

    if ((char)IndexInBounds(tabIndex))   // 0x00593e90 (eqgame tests its low byte)
    {
        int tabCount = GetNumTabs(); // 0x00593740
        CXRect tempRect = GetPageClientRect();   // 0x00593930

        CTAFrameDraw* sidl = TabBorderTemplate;
        int frameW1, frameW2;
        {
            CXSize tmp2;
            tmp2 = sidl->Pieces[0]->Size;
            tmp = sidl->Pieces[2]->Size;
            frameW2 = tmp.cx;
            frameW1 = tmp2.cx;
        }

        CXRect* pT = &tempRect;
        tabRect.left = pT->left;
        int leftPart = (tempRect.right - frameW1 - frameW2 - tabRect.left) * tabIndex / tabCount;
        tabRect.right = (tempRect.right - frameW1 - frameW2 - tabRect.left) * (tabIndex + 1) / tabCount - leftPart;

        tmp.cy = TabHeight;

        CXRect* pr = &GetClientRect();
        int base = pr->left;
        tabRect.left = base;
        tabRect.top = pr->top;
        tabRect.right += tabRect.left;
        tabRect.bottom = pr->top + tmp.cy;

        pr = &GetPageClientRect();   // 0x00593930
        int delta = pr->left - base;
        tabRect.left = base + delta;
        tabRect.right += delta;

        tmp = PageBorderTemplate->Pieces[0]->Size;
        tabRect.left += tmp.cx;
        tabRect.right += tmp.cx;
        tabRect.left += leftPart;
        tabRect.right += leftPart;
    }

        return tabRect;
}
#pragma optimize("", on)
