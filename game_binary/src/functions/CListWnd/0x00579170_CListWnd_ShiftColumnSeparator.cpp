// 0x00579170 CListWnd::ShiftColumnSeparator (MMOBUGS, Mac ShiftColumnSeparator(int, int)): widens col by delta, the next column keeping
// its width, when both stay at least their minimum widths
#include "CListWnd.h"



#pragma optimize("t", on)

void CListWnd::ShiftColumnSeparator(int col, int delta)
{
    if (col < 0) return;

    int count = Columns.count;
    if (count < 1) count = 1;
    if (col >= count - 1) return;

    if (delta == 0) return;

    int nextCol = col + 1;
    int minWidth1 = GetColumnMinWidth(col);
    int minWidth2 = GetColumnMinWidth(nextCol);
    int width1 = GetColumnWidth(col);
    int newWidth1 = width1 + delta;
    int width2 = GetColumnWidth(nextCol);

    if (newWidth1 < minWidth1) return;
    if (width2 < minWidth2) return;

    SetColumnWidth(col, newWidth1);
    SetColumnWidth(nextCol, width2);
}

#pragma optimize("", on)
