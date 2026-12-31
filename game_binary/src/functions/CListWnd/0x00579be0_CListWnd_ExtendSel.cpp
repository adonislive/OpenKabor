// 0x00579be0 CListWnd::ExtendSel (MMOBUGS, Mac ExtendSel(int)): selects every line from the current one to row (ClearAllSel 0x00579cc0
// first); with no current line it toggles row (ToggleSel 0x00579b10)
#include "CListWnd.h"
#include "SListWndLine.h"   // the element
#pragma optimize("t", on)





void CListWnd::ExtendSel(int row)
{
    if (row >= 0 && row < Lines.count) {
        int curSel = CurSel;
        if (curSel >= 0 && curSel < Lines.count) {
            ClearAllSel();
            if (row > curSel) {
                int i = curSel;
                if (i <= row) {
                    do {
                        Lines[i].Selected = 1;
                        i++;
                    } while (i <= row);
                    CurSel = curSel;
                    return;
                }
            }
            else {
                int j = row;
                do {
                    Lines[j].Selected = 1;
                    j++;
                } while (j <= curSel);
            }
            CurSel = curSel;
            return;
        }
        ToggleSel(row);
    }
}
