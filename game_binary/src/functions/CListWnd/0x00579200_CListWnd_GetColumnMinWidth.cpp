// 0x00579200 CListWnd::GetColumnMinWidth (MMOBUGS GetColumnMinWidth(int) const): the column's MinWidth (-1 reads column 0); 0 for the
// single default column, -1 out of range

#include "CListWnd.h"
#include "SListWndColumn.h"   // the element
#pragma optimize("t", on)







int CListWnd::GetColumnMinWidth(int col) const   // 0x00579200
{
    if (col == -1)
        col = 0;
    else if (col < 0)
        goto bad;
    {
        int count = Columns.count;
        int limit = count < 1 ? 1 : count;
        if (col < limit) {
            if (col == 0 && count == 1)
                return col;
            return Columns[col].MinWidth;
        }
    }
bad:
    return -1;
}

#pragma optimize("", on)
