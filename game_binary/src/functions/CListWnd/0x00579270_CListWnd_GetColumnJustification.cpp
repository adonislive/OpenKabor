#include "CListWnd.h"
#include "SListWndColumn.h"   // the element (was the local view SListWndColumn_GCJ, whose flags was unsigned: the shift stays logical)
#pragma optimize("t", on)





// 0x00579270 CListWnd::GetColumnJustification (MMOBUGS GetColumnJustification(int) const): bits 3-4 of the column's Flags, -1 out of range
int CListWnd::GetColumnJustification(int col) const   // 0x00579270
{
    if (col >= 0) {
        int count = Columns.count;
        int limit;
        if (count < 1)
            limit = 1;
        else
            limit = count;
        if (col < limit) {
            return (int)((((unsigned int)Columns[col].Flags) >> 3) & 3);
        }
    }
    return -1;
}
