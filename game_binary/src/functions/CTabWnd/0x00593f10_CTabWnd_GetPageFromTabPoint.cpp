
// 0x00593f10 CTabWnd::GetPageFromTabPoint (MMOBUGS CPageWnd* GetPageFromTabPoint(CXPoint) const; was ours,
// GetTabPageFromMousePosition): the page whose tab rect (GetTabRect 0x00593780) holds the point, else 0



#pragma optimize("t", on)
#include "CTabWnd.h"
#include "CXPoint.h"
CPageWnd* CTabWnd::GetPageFromTabPoint(CXPoint pt) const   // 0x00593f10
{
    int tabCount = GetNumTabs(); // 0x00593740
    int i = 0;
    if (i < tabCount) {
        do {
            CXRect* r = &GetTabRect(i);   // 0x00593780
            if (pt.x >= r->left && pt.x < r->right) {
                if (pt.y >= r->top && pt.y < r->bottom) {
                    return GetPageFromTabIndex(i); // 0x00593ec0
                }
            }
            i++;
        } while (i < tabCount);
    }
    return 0;
}
#pragma optimize("", on)
