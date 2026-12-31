// 0x00579410 CListWnd::GetColumnAnimation (MMOBUGS; was ours, GetColumnHeaderTexture): the column's header texture (SListWndColumn +0x18), which DrawHeader 0x0057ad80 always draws; 0 out of
// range or for the single default column

#include "CListWnd.h"
#include "SListWndColumn.h"   // the element
#pragma optimize("t", on)



#pragma optimize("t", on)





// 0x00579410
const CTextureAnimation* CListWnd::GetColumnAnimation(int col) const   // 0x00579410
{
    if (col >= 0) {
        int len = Columns.count;
        int count;
        if (len < 1)
            count = 1;
        else
            count = len;
        if (col < count) {
            if (col != 0 || len != 1) {
                return (const CTextureAnimation*)Columns[col].HeaderTexture;   // the column keeps it as an int (SListWndColumn.h)
            }
        }
    }
    return 0;
}

#pragma optimize("", on)
