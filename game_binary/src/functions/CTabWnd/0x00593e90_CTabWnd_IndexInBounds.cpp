
// 0x00593e90 CTabWnd::IndexInBounds (MMOBUGS bool IndexInBounds(int) const; was ours, IsValidTabIndex): whether 0 <= tabIndex < the
// number of tabs (GetNumTabs 0x00593740); its callers test the result's low byte
// Left on purpose (measured): MMOBUGS returns bool; so declared, this function's code is 0x20 bytes instead of eqgame's
// 0x30, so it returns int
#pragma optimize("t", on)
#include "CTabWnd.h"
int CTabWnd::IndexInBounds(int tabIndex) const   // 0x00593e90
{
    if (tabIndex >= 0) {
        int tabCount = GetNumTabs(); // 0x00593740
        if (tabIndex < tabCount) {
            return 1;
        }
    }
    return 0;
}
#pragma optimize("", on)
