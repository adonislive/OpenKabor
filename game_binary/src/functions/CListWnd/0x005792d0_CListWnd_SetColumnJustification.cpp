// 0x005792d0 CListWnd::SetColumnJustification (MMOBUGS, Mac SetColumnJustification(int, int)): justification's low two bits into bits
// 3-4 of the column's Flags, when the column is in range

#include "CListWnd.h"
#include "SListWndColumn.h"   // the element
#pragma optimize("t", on)





void CListWnd::SetColumnJustification(int column, int justification)
{
    if (column >= 0) {
        int count = Columns.count;
        int limit;
        if (count < 1)
            limit = 1;
        else
            limit = count;
        if (column < limit) {
            Columns[column].Flags &= ~0x18;
            Columns[column].Flags |= ((justification & 3) * 8) & 0x18;
        }
    }
}

#pragma optimize("", on)
