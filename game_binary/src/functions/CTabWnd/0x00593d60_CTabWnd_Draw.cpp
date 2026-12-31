#include "CTabWnd.h"
// 0x00593d60 CTabWnd::Draw (Mac, MMOBUGS int Draw() const; MMOBUGS eqgame.h's CTabWnd__Draw 0x593D60): draws every tab but the current
// one (DrawTab 0x00593f80), then the current page's border (DrawCurrentPage 0x00594410), then the current tab; a negative result stops
// it and is returned
#pragma optimize("s", off)
// 0x00593d60
int CTabWnd::Draw() {
    int drawResult = 0;
    int tabCount = GetNumTabs(); // 0x00593740
    int tab = 0;
    if (tab < tabCount) {
        do {
            if (tab != GetActiveTab()) {
                drawResult = DrawTab(tab);   // 0x00593f80
                if (drawResult < 0) return drawResult;
            }
            tab++;
        } while (tab < tabCount);
    }
    if (drawResult >= 0) {
        int result = ((const CTabWnd*)this)->DrawCurrentPage();   // 0x00594410
        if (result < 0) return result;
        return DrawTab(GetActiveTab());   // 0x00593f80
    }
    return drawResult;
}
#pragma optimize("", on)
