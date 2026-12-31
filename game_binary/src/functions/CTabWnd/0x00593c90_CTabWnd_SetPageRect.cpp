#include "CXWnd.h"
#include "CTabWnd.h"
#pragma optimize("t", on)
// 0x00593c90 CTabWnd::SetPageRect (Mac, MMOBUGS SetPageRect(CXRect); was ours, UpdateTabPages): stores rect as the page rect
// (TabContentOffsets), then moves every page (CXWnd::MoveAndInvalidate 0x00573600) to the page inner rect (GetPageInnerRect 0x00593980)
// in client coordinates; UpdatePage 0x00593e20 calls it
//
// Source shape: the page inner rect goes into its own local r, which the compiler places in the parameter's home once rect is dead
// (the caller's argument slots), so the frame adds no bytes, as eqgame's
#include "Interlocked.h"




// 0x00593c90
void CTabWnd::SetPageRect(CXRect rect)   // 0x00593c90
{
    TabContentOffsets.left = rect.left;
    TabContentOffsets.top = rect.top;
    TabContentOffsets.right = rect.right;
    TabContentOffsets.bottom = rect.bottom;

    CXRect r = GetPageInnerRect(); // 0x00593980

    CXRect* cr = &GetClientRect();
    int clientLeft = cr->left;
    int ct = cr->top;

    r.left -= clientLeft;
    r.right -= clientLeft;
    r.top -= ct;
    r.bottom -= ct;

    int tabCount = GetNumTabs(); // 0x00593740
    for (int i = 0; i < tabCount; i++) {
        CXWnd* page = (CXWnd*)GetPageFromTabIndex(i); // 0x00593ec0
        if (page) {
            page->MoveAndInvalidate(*(CXRect*)&(r)); // 0x00573600
        }
    }
}
#pragma optimize("", on)
