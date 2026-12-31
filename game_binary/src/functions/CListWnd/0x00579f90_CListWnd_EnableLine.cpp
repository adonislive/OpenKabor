// 0x00579f90 CListWnd::EnableLine (Zeal's ContextMenu::EnableLine, MMOBUGS, Mac EnableLine(int, bool)): the line's Enabled; a disabled
// selected line is unselected (ClearSel 0x00579d10)

#include "CListWnd.h"
#include "SListWndLine.h"   // the element

#pragma optimize("t", on)





void CListWnd::EnableLine(int row, bool bEnable)
{
    if (row >= 0 && row < Lines.count) {
        SListWndLine& line = Lines[row];
        line.Enabled = bEnable;
        if (!bEnable && line.Selected) {
            ClearSel(row);   // 0x00579d10
        }
    }
}

#pragma optimize("", on)
