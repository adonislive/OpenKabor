// 0x00578e80 CListWnd::GetItemData (Zeal's ListWnd::GetItemData, MMOBUGS, Mac GetItemData(int) const): the row's Data, -1 out of range

#include "CListWnd.h"
#include "SListWndLine.h"   // the element
#pragma optimize("t", on)




#pragma optimize("t", on)




unsigned int CListWnd::GetItemData(int row) const   // 0x00578e80
{
    if (row >= 0 && row < Lines.count) {
        SListWndLine& line = Lines[row];
        return line.Data;
    }
    return -1;
}

#pragma optimize("", on)
