// 0x00579dc0 CListWnd::SetItemText (Zeal's ListWnd::SetItemText, MMOBUGS, Mac SetItemText(int, int, CXStr)): the cell's text, the row's
// cells grown to col + 1 first (ResizeItemArray 0x0057d0f0)

#include "CListWnd.h"
#include "SListWndLine.h"   // the line and its cells (were the local views SListWndLine_SIT / SListWndCell_SIT; the cells read through the same array copy as Lines)
// Left on purpose: the definer's declaration -- 0x0057d0f0 / 0x0057d610, a line's cell-array resize and copy (ArrayClass<SListWndCell>), are still defined on CListItemArray under those link names (name_va.txt; CListWnd/0x0057d0f0, 0x0057d610), so the call goes through it.
struct CListItemArray { void ResizeItemArray(int count); };   // a list line's cell array: the definer's declaration (?ResizeItemArray@CListItemArray@@QAEXH@Z, 0x0057d0f0)
extern "C" {
    void FreeRep();   // 0x00575dc0
}

#pragma optimize("t", on)

extern "C" void g_ctx_pad_sit(void) { }

#include "CXStr.h"
struct CXStr_sit {
    int* rep_sit;
    void FreeRep(int* old_rep);   // 0x00575dc0
    ~CXStr_sit() {
        if (rep_sit) FreeRep(rep_sit);   // 0x00575dc0
    }
};







// 0x00579dc0
void CListWnd::SetItemText(int row, int col, CXStr text)
{
    if (row < 0 || row >= Lines.count)
        return;
    SListWndLine& line = Lines[row];
    if (col < 0)
        return;
    if (col >= line.Cells.count) {
        ((CListItemArray*)&line.Cells)->ResizeItemArray(col + 1);   // 0x0057d0f0
        if (line.Cells.data != 0) {
            line.Cells.count = col + 1;
        }
    }
    SListWndCell& cell = line.Cells[col];
    cell.Text.operator=(*(CXStr*)&(*(CXStr_sit*)&text)); // 0x00576140
}
