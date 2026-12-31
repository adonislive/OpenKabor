// 0x005794d0 CListWnd::GetColumnAnimationMouseOver (MMOBUGS; was ours, GetColumnHoverTexture): the column's mouse-over texture (+0x20), which DrawHeader 0x0057ad80 draws while the mouse is over the
// header; 0 out of range or for the single default column
#include "CListWnd.h"
#include "SListWndColumn.h"   // the element
#pragma optimize("t", on)





const CTextureAnimation* CListWnd::GetColumnAnimationMouseOver(int col) const   // 0x005794d0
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
                return (const CTextureAnimation*)Columns[col].Unknown20;   // the column keeps it as an int (SListWndColumn.h)
            }
        }
    }
    return 0;
}
