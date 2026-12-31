// 0x00579d70 CListWnd::SetItemData (Zeal's ListWnd::SetItemData, MMOBUGS, Mac SetItemData(int, unsigned int)): the row's Data, when the
// row is in range

#include "CListWnd.h"
#include "SListWndLine.h"   // the element
#pragma optimize("t", on)




void CListWnd::SetItemData(int row, unsigned int data)
{
    if (row >= 0 && row < Lines.count) {
        Lines[row].Data = data;
    }
}

#pragma optimize("", on)
