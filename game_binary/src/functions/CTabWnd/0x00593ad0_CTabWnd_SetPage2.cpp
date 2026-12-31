
// 0x00593ad0 CTabWnd::SetPage (Mac, MMOBUGS SetPage(CPageWnd*, bool)): finds page among the tabs (GetPageFromTabIndex 0x00593ec0) and
// selects its index (SetPage(int, bool) 0x00593a10); HandleLButtonDown 0x00593dc0 selects a clicked tab with it

#pragma optimize("t", on)
#include "CTabWnd.h"
void CTabWnd::SetPage(CPageWnd* page, bool notify)   // 0x00593ad0
{
    int tabCount = GetNumTabs(); // 0x00593740
    for (int i = 0; i < tabCount; i++) {
        if (page == GetPageFromTabIndex(i)) { // 0x00593ec0
            SetPage(i, notify); // 0x00593a10
            return;
        }
    }
}
#pragma optimize("", on)
