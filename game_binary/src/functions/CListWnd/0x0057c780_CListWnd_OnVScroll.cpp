
// 0x0057c780 CListWnd::OnVScroll (Mac, MMOBUGS OnVScroll(EScrollCode, int); slot 44): CXWnd's scroll 0x005744d0, then
// CalculateFirstVisibleLine 0x0057ba10 when it succeeds; returns the base's result

#include "CListWnd.h"
#pragma optimize("t", on)



// 0x0057c780
int CListWnd::OnVScroll(unsigned long action, int pos)   // 0x0057c780
{
    int result = CXWnd::OnVScroll(action, pos);   // 0x005744d0 (the base-class member, called directly)
    if (result >= 0)
        CalculateFirstVisibleLine();
    return result;
}
