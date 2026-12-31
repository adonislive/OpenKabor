// 0x0057b880 CListWnd::CalculateLineHeights (MMOBUGS CalculateLineHeights(); was ours, UpdateListItemHeights): sets RecalcHeights,
// refills every line's Height from GetItemHeight 0x0057b6d0, then clears it

#include "CListWnd.h"
#include "SListWndLine.h"   // the element




#pragma optimize("t", on)

void CListWnd::CalculateLineHeights()   // 0x0057b880
{
    int i = 0;
    char* recalc = &RecalcHeights;
    *recalc = 1;
    if (Lines.count > 0) {
        do {
            SListWndLine& row = Lines[i];
            row.Height = GetItemHeight(i);
            i++;
        } while (i < Lines.count);
    }
    RecalcHeights = 0;
}
