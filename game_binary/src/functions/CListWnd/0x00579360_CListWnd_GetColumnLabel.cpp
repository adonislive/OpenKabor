
// 0x00579360 CListWnd::GetColumnLabel -- MMOBUGS, Mac / PPC GetColumnLabel(int) const, returns CXStr by value
// (was int* GetColumnLabel(int* pOut, int col) with the hidden pointer and the reference increment written by hand;
// the CXStr copy ctor makes the same increment, as in CXWnd::GetWindowTextA 0x004082f6).
// One column and index 0: the window's own text (CXWnd::GetWindowTextA); past the columns: the default string.
#include "CListWnd.h"
#include "SListWndColumn.h"   // the column

#pragma optimize("t", on)


CXStr CListWnd::GetColumnLabel(int col) const   // 0x00579360
{
    if (col >= 0) {
        int len = Columns.count;
        int count;
        if (len < 1)
            count = 1;
        else
            count = len;
        if (col < count) {
            if (col == 0 && len == 1)
                return GetWindowTextA(); // 0x004082f6
            return Columns[col].Text;
        }
    }
    return CXStr("******");   // 0x00575f30; 0x0062a9a0
}
