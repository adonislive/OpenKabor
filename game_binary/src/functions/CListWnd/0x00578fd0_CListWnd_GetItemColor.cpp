#include "CListWnd.h"
#include "SListWndLine.h"   // the line and its cells (were the local views SListWndLine_Color / SListWndCell_Color, then the array copies ArrayRows_Color / ArrayCells_Color)
#pragma optimize("t", on)


// 0x00578fd0 CListWnd::GetItemColor (MMOBUGS, Mac GetItemColor(int, int) const): the cell's colour, 0xff000000 out of range
unsigned long CListWnd::GetItemColor(int row, int col) const   // 0x00578fd0
{
    if (row >= 0 && row < Lines.count) {
        SListWndLine& line = Lines[row];
        if (col >= 0 && col < line.Cells.count) {
            SListWndCell& cell = line.Cells[col];
            return cell.Color;
        }
    }
    return 0xff000000;
}
