#include "CListWnd.h"
#include "SListWndColumn.h"   // the element
#pragma optimize("t", on)





// 0x00579470 CListWnd::GetColumnAnimationSelected (MMOBUGS; was ours, GetColumnSortTexture): the column's sort texture (+0x1C), which DrawHeader 0x0057ad80 draws for the sort column; 0 out of range
// or for the single default column
const CTextureAnimation* CListWnd::GetColumnAnimationSelected(int col) const   // 0x00579470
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
                return (const CTextureAnimation*)Columns[col].SortTexture;   // the column keeps it as an int (SListWndColumn.h)
            }
        }
    }
    return 0;
}
