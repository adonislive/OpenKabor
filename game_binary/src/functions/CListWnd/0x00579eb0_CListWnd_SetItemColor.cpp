// 0x00579eb0 CListWnd::SetItemColor (Zeal's ContextMenu::SetItemColor, MMOBUGS, Mac SetItemColor(int, int, unsigned long)): the cell's
// colour, the row's cells grown to col + 1 first (ResizeItemArray 0x0057d0f0)

#include "CListWnd.h"
#include "SListWndLine.h"   // the line and its cells (were the local views SListWndLine_SIC / SListWndCell_SIC; the cells read through the same array copy as Lines)
// Left on purpose: the definer's declaration -- 0x0057d0f0 / 0x0057d610, a line's cell-array resize and copy (ArrayClass<SListWndCell>), are still defined on CListItemArray under those link names (name_va.txt; CListWnd/0x0057d0f0, 0x0057d610), so the call goes through it.
struct CListItemArray { void ResizeItemArray(int count); };   // a list line's cell array: the definer's declaration (?ResizeItemArray@CListItemArray@@QAEXH@Z, 0x0057d0f0)

#pragma optimize("t", on)




void CListWnd::SetItemColor(int row, int col, unsigned long color)   // 0x00579eb0
{
    if (row >= 0 && row < Lines.count) {
        SListWndLine& line = Lines[row];
        if (col >= 0) {
            if (col >= line.Cells.count) {
                ((CListItemArray*)&line.Cells)->ResizeItemArray(col + 1);   // 0x0057d0f0
                if (line.Cells.data != 0) {
                    line.Cells.count = col + 1;
                }
            }
            SListWndCell& cell = line.Cells[col];
            cell.Color = color;
        }
    }
}

#pragma optimize("", on)
