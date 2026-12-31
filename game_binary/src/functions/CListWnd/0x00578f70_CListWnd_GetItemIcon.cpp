#include "CListWnd.h"
#include "SListWndLine.h"   // the line and its cells (were the local views SListWndLine_Icon / SListWndCell_Icon; the cells read through the same array copy as Lines)
#pragma optimize("t", on)






// 0x00578f70 CListWnd::GetItemIcon (MMOBUGS GetItemIcon(int, int) const): the cell's icon (its texture animation), 0 out of range
const CTextureAnimation* CListWnd::GetItemIcon(int row, int col) const   // 0x00578f70
{
    if (row >= 0 && row < Lines.count) {
        SListWndLine& line = Lines[row];
        if (col >= 0 && col < line.Cells.count) {
            SListWndCell& cell = line.Cells[col];
            return (const CTextureAnimation*)cell.TextureAnimation;   // the cell keeps it as an int (SListWndLine.h)
        }
    }
    return 0;
}
