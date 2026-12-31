// 0x00579cc0 CListWnd::ClearAllSel (MMOBUGS, Mac ClearAllSel()): no current row or column, and every line unselected

#include "CListWnd.h"
#include "SListWndLine.h"   // the element
#pragma optimize("t", on)



#pragma optimize("t", on)





void CListWnd::ClearAllSel()
{
    CurSel = -1;
    CurCol = -1;
    for (int i = 0; i < Lines.count; i++) {
        Lines[i].Selected = 0;
    }
}

#pragma optimize("", on)
