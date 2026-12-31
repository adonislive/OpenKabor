// 0x0057bb40 CListWnd::GetItemRect (Mac, MMOBUGS GetItemRect(int, int) const): the rect of row (below the header, scrolled by
// VScrollPos) and, for col >= 0, of that column's cell in it; a fixed-height list computes the row's top, the others add up the
// lines' heights (GetItemHeight 0x0057b6d0)

#include "CListWnd.h"




#pragma optimize("t", on)

#include "CTextureFont.h"
// 0x0057bb40
CXRect CListWnd::GetItemRect(int row, int col) const
{
    CXRect rect = GetClientRect();   // slot 54 (CXWnd's 0x00572390)
    CXRect r;

    int leftInit = *(volatile int*)&rect.left;
    int topInit = *(volatile int*)&rect.top;
    r.left = leftInit + 1;
    r.top = topInit;
    r.right = rect.right;
    r.bottom = rect.bottom;

    if (WindowStyleFlags & 0x200000) {
        r.top = FontPointer->GetHeight() + 4 + topInit;
    }

    int lineIndex;
    int yPos = r.top - VScrollPos;

    if (FixedHeight != 0 && row >= 0 && row < Lines.count) {
        int rowTop = GetItemHeight(row) * row + yPos;   // 0x0057b6d0
        r.bottom = GetItemHeight(row) + rowTop;   // 0x0057b6d0

        if (col >= 0) {
            int i = 0;
            while (true) {
                int colCount = Columns.count;
                if (colCount < 1) colCount = 1;
                if (i >= colCount) break;
                r.right = r.left + GetColumnWidth(i);   // 0x00579090
                if (i == col) {
                    r.top = rowTop;
                    return *(CXRect*)&r;
                }
                r.left = r.right;
                i++;
            }
        }
        r.top = rowTop;
        return *(CXRect*)&r;
    }

    lineIndex = 0;
    while (lineIndex < Lines.count) {
        {
            int newBottom = GetItemHeight(lineIndex) + yPos;   // 0x0057b6d0
            if (lineIndex == row) {
                r.top = yPos;
                r.bottom = newBottom;
                if (col >= 0) {
                    int j = 0;
                    while (true) {
                        int colCount = Columns.count;
                        if (colCount < 1) colCount = 1;
                        if (j >= colCount) break;
                        r.right = r.left + GetColumnWidth(j);   // 0x00579090
                        if (j == col) return *(CXRect*)&r;
                        r.left = r.right;
                        j++;
                    }
                }
                break;
            }
            yPos = newBottom;
            lineIndex++;
        }
    }

    return *(CXRect*)&r;
}

#pragma optimize("", on)
