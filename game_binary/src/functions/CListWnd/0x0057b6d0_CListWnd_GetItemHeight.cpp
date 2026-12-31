// 0x0057b6d0 CListWnd::GetItemHeight (MMOBUGS, Mac GetItemHeight(int) const): the row's height: 0 out of range or with no font;
// LineHeight for a fixed-height list; the line's cached Height unless RecalcHeights is set; else the font height times the lines
// column 0's text wraps to (in a list of one column; DrawWrappedText 0x005a4970), kept as the cache

#include "CListWnd.h"
#include "SListWndLine.h"   // the element
#pragma optimize("t", on)


#include "CXStr.h"


struct SListWndLine;




#include "CTextureFont.h"
inline SListWndLine& LineAt_GIH(const ArrayClass<SListWndLine>& lines, int index)   // line i in this file's line layout; past the end, the first (an inline function as the original's code needs)
{
    if (index < lines.count && lines.data != 0)
        return ((SListWndLine*)lines.data)[index];
    return *(SListWndLine*)lines.data;
}

// 0x0057b6d0
int CListWnd::GetItemHeight(int itemIndex) const   // 0x0057b6d0
{
    if (itemIndex < 0 || itemIndex >= Lines.count || FontPointer == 0)
        return 0;

    if (FixedHeight)
        return LineHeight;

    SListWndLine* row = &LineAt_GIH(Lines, itemIndex);

    if (!RecalcHeights && row->Height > 0)
        return row->Height;

    CXRect rect = GetClientRect();

    rect.left++;
    CXRect textRect = rect;
    textRect.left += 2;
    textRect.right -= 2;

    CXStr text = GetItemText(itemIndex, 0);

    int numLines = 1;
    if (Columns.count < numLines || Columns.count == numLines) {
        numLines = FontPointer->DrawWrappedText(text, 0, 0, textRect.Width(),   // 0x005a4970; 0x004187e6
                                         textRect, 0, 2, 0);
    }

    int total = FontPointer->GetHeight() * numLines;
    row->Height = total;

    return total;
}
