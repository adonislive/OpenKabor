#include "CListWnd.h"
#include "SListWndColumn.h"   // the element
#pragma optimize("t", on)





// 0x00579120 CListWnd::SetColumnWidth (MMOBUGS, Mac SetColumnWidth(int, int)): the column's Width, when the column is in range
void CListWnd::SetColumnWidth(int col, int width)
{
    if (col >= 0) {
        int count = Columns.count;
        int limit;
        if (count < 1)
            limit = 1;
        else
            limit = count;
        if (col < limit) {
            Columns[col].Width = width;
        }
    }
}
