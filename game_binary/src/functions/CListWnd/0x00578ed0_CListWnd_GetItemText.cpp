// 0x00578ed0 CListWnd::GetItemText (Zeal's ListWnd::GetItemText, MMOBUGS, Mac GetItemText(int, int) const): the cell's text by value,
// the empty string out of range. Source shape: one empty-string return per failed check, as eqgame has them.
#include "CListWnd.h"
#include "SListWndLine.h"   // the line and its cells (were the local views SLine / SCell and the copy ArrayClass_lw)

extern "C" int g_0x0062ffe0;  // EmptyStringValue


#pragma optimize("t", on)
// 0x00578ed0
CXStr CListWnd::GetItemText(int row, int col) const
{
    if (row >= 0 && row < Lines.count) {
        SListWndLine& line = Lines[row];
        if (col >= 0 && col < line.Cells.count)
            return line.Cells[col].Text;
        return CXStr((const char*)&g_0x0062ffe0);
    }
    return CXStr((const char*)&g_0x0062ffe0);
}
#pragma optimize("", on)
