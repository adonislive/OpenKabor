
// 0x00593ec0 CTabWnd::GetPageFromTabIndex (MMOBUGS CPageWnd* GetPageFromTabIndex(int) const; was ours, GetPageAtIndex): Pages[pageIndex]
// when the index is in bounds (IndexInBounds 0x00593e90), else 0
#pragma optimize("t", on)
#include "CTabWnd.h"
CPageWnd* CTabWnd::GetPageFromTabIndex(int pageIndex) const   // 0x00593ec0
{
    if ((char)IndexInBounds(pageIndex))   // 0x00593e90 (eqgame tests its low byte)
        return Pages[pageIndex];
    return 0;
}
#pragma optimize("", on)
