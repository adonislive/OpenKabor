// 0x00579030 CListWnd::GetColumnFlags (MMOBUGS GetColumnFlags(int) const): the column's Flags; 0 out of range or for the single default column

#include "CListWnd.h"
#include "SListWndColumn.h"   // the element
#pragma optimize("t", on)



#pragma optimize("t", on)





// 0x00579030
unsigned int CListWnd::GetColumnFlags(int col) const   // 0x00579030
{
    if (col >= 0) {
        int count = Columns.count;
        int limit;
        if (count < 1)
            limit = 1;
        else
            limit = count;
        if (col < limit) {
            if (col == 0 && count == 1)
                return 0;
            SListWndColumn& column = Columns[col];
            return column.Flags;
        }
    }
    return 0;
}

#pragma optimize("", on)
