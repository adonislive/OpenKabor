#include "CListWnd.h"
#pragma optimize("t", on)


// 0x00578e60 CListWnd::GetCurCol (MMOBUGS, Mac GetCurCol() const): CurCol, or -1 past the last column (one column when there are none)
int CListWnd::GetCurCol() const {   // 0x00578e60
    int numCols = Columns.count;
    int maxCols;
    if (numCols < 1)
        maxCols = 1;
    else
        maxCols = numCols;
    int col = CurCol;
    if (col >= maxCols) col = -1;
    return col;
}

#pragma optimize("", on)
