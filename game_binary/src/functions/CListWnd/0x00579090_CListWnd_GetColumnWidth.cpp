// 0x00579090 CListWnd::GetColumnWidth (MMOBUGS, Mac GetColumnWidth(int) const): the column's Width; the single default column spans the
// client rect; -1 out of range

#include "CListWnd.h"
#include "SListWndColumn.h"   // the element
#pragma optimize("t", on)



#pragma optimize("t", on)






// 0x00579090
int CListWnd::GetColumnWidth(int col) const   // 0x00579090
{
    if (col >= 0) {
        int count = Columns.count;
        int limit;
        if (count < 1)
            limit = 1;
        else
            limit = count;
        if (col < limit) {
            if (col == 0 && count == 1) {
                CXRect rect = GetClientRect();
                volatile int* vl = &rect.left;
                int left = *vl + 1;
                return rect.right - left;
            }
            return Columns[col].Width;
        }
    }
    return -1;
}

#pragma optimize("", on)
