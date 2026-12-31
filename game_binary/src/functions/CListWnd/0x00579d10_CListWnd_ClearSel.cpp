// 0x00579d10 CListWnd::ClearSel (MMOBUGS ClearSel(int)): unselects the row, clearing the current row
// and column if it was current. Was ours, EnableLine2.

#include "CListWnd.h"
#include "SListWndLine.h"   // the element
#pragma optimize("t", on)





void CListWnd::ClearSel(int row)   // 0x00579d10
{
    if (row < 0 || row >= Lines.count)
        return;

    if (row == CurSel) {
        CurSel = -1;
        CurCol = -1;
    }

    Lines[row].Selected = 0;
}

#pragma optimize("", on)
