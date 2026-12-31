
// 0x0057abd0 CListWnd::DrawColumnSeparators (MMOBUGS, Mac DrawColumnSeparators() const; slot 64): with a header (style 0x200000),
// draws ColumnSeparatorTexture as a 2-pixel bar down the middle of each separator between columns (GetSeparatorRect 0x0057c7d0),
// clipped to the client clip rect; 0, -1 without a header

#include "CListWnd.h"
#pragma optimize("t", on)

#include "CTextureAnimation.h"



int CListWnd::DrawColumnSeparators() const   // 0x0057abd0
{
    if (!(WindowStyleFlags & 0x200000)) return -1;

    CXRect clipRect = GetClientClipRect();

    int n = Columns.count;
    if (n < 1) n = 1;
    int limit = n - 1;

    for (int i = 0; i < limit; i++) {
        CXRect sepRect = GetSeparatorRect(i);

        int midX = sepRect.left + (sepRect.right - sepRect.left) / 2;
        sepRect.left = midX - 1;
        sepRect.right = midX + 1;

        ColumnSeparatorTexture->Draw(sepRect, clipRect, -1, 0xff000000); // 0x00596140
    }

    return 0;
}
#pragma optimize("", on)
