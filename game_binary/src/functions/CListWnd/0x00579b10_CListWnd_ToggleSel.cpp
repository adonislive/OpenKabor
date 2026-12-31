// 0x00579b10 CListWnd::ToggleSel (MMOBUGS ToggleSel(int)): selects an unselected row and makes it current; unselects a selected one,
// clearing the current row and column if it was current

#include "CListWnd.h"
#include "SListWndLine.h"   // the element
#pragma optimize("t", on)




void CListWnd::ToggleSel(int row)
{
    if (row < 0 || row >= Lines.count)
        return;
    if (Lines[row].Selected) {
        if (CurSel == row) {
            CurSel = -1;
            CurCol = -1;
        }
        Lines[row].Selected = 0;
    } else {
        CurSel = row;
        Lines[row].Selected = 1;
    }
}

#pragma optimize("", on)
