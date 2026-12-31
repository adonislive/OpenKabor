#include "CXWnd.h"
#include "CPageWnd.h"

#pragma optimize("t", on)
// 0x00593a10 CTabWnd::SetPage (Mac, MMOBUGS SetPage(int, bool); was ours, SetActivePage): when pageIndex is in bounds (IndexInBounds
// 0x00593e90) and not the current tab, hides the current page and shows the new one (CXWnd::Show 0x00572310), makes it current, and
// when notifyParent tells the parent (WndNotification, slot 33, CXWnd's 0x00575470, message 1) the new index, the previous one and
// both pages
#include "CTabWnd.h"
void CTabWnd::SetPage(int pageIndex, bool notifyParent)   // 0x00593a10
{
    if ((char)IndexInBounds(pageIndex)) {   // 0x00593e90 (eqgame tests its low byte)
        if (GetCurrentTabIndex() != pageIndex) { // 0x00593750
            CPageWnd* currentPage = GetCurrentPage(); // 0x00593760
            CPageWnd* newPage = GetPageFromTabIndex(pageIndex); // 0x00593ec0
            if (currentPage) currentPage->Show(0, 1); // 0x00572310
            if (newPage) newPage->Show(1, 1); // 0x00572310
            struct { int eventPageIndex; int previousTabIndex; CPageWnd* newPage; CPageWnd* oldPage; } L;   // the notification's data
            int prev = CurrentPage;
            CurrentPage = pageIndex;
            if (notifyParent) {
                if (ParentWnd != 0) {
                    L.eventPageIndex = pageIndex;
                    L.previousTabIndex = prev;
                    L.newPage = GetPageFromTabIndex(pageIndex); // 0x00593ec0
                    L.oldPage = GetPageFromTabIndex(L.previousTabIndex); // 0x00593ec0
                    ParentWnd->WndNotification(this, 1, &L.eventPageIndex);   // slot 33
                }
            }
        }
    }
}
#pragma optimize("", on)
