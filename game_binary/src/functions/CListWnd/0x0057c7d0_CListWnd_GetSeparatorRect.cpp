// COMPILE_FLAGS: /O2

#include "CListWnd.h"
#include "SListWndColumn.h"
// 0x0057c7d0 CListWnd::GetSeparatorRect (Mac, MMOBUGS GetSeparatorRect(int) const): the 6-pixel-wide rect of the separator after
// column columnIndex, across the header (GetHeaderRect 0x0057cf00); an empty rect for the last column or out of range
struct CXRect_S {
    int left;
    int top;
    int right;
    int bottom;
};



// 0x0057c7d0
CXRect CListWnd::GetSeparatorRect(int columnIndex) const   // 0x0057c7d0
{
    CXRect_S res;
    res.left = 0;
    res.top = 0;
    res.right = 0;
    res.bottom = 0;
    int columnCount = Columns.count;
    if (columnCount < 1) {
        columnCount = 1;
    }
    if (columnIndex >= 0 && columnIndex < columnCount - 1) {
        CXRect_S* columnInfo = (CXRect_S*)&GetHeaderRect(-1);
        int xPosition = columnInfo->left;
        res.top = columnInfo->top;
        res.bottom = columnInfo->bottom;
        SListWndColumn* column;
        int currentColumn;
        for (currentColumn = 0; currentColumn <= columnIndex; currentColumn++) {
            if (currentColumn < Columns.count && currentColumn >= 0 && Columns.data != 0) {
                column = &Columns.data[currentColumn];
            } else {
                column = Columns.data;
            }
            xPosition += column->Width;
        }
        res.left = xPosition - 3;
        res.right = xPosition + 3;
                return *(CXRect*)&res;
    }
        return *(CXRect*)&res;
}
