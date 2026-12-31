
// 0x0057aca0 CListWnd::DrawSeparator (MMOBUGS, Mac DrawSeparator(int) const; slot 65): draws SeparatorTexture as a 4-pixel bar
// across the middle of the row's rect (GetItemRect 0x0057bb40), clipped below the header; 0. Draw 0x0057b370 calls it for a
// separator line (Data 0x40000000).

#include "CListWnd.h"
#pragma optimize("t", on)

#include "CTextureAnimation.h"




int CListWnd::DrawSeparator(int row) const   // 0x0057aca0
{

    GetClientRect();   // the result unused
    CXRect clipRect = GetClientClipRect();

    if (WindowStyleFlags & 0x200000) {
        clipRect.top = GetHeaderRect(-1).bottom;
    }

    CXRect itemRect = this->GetItemRect(row, -1);   // 0x0057bb40 (definer returns CXRect by value, const)

    int height = itemRect.bottom - itemRect.top;
    itemRect.top = itemRect.top + height/2 - 2;
    itemRect.bottom = itemRect.top + 4;
    itemRect.right -= 3;
    itemRect.left += 2;

    SeparatorTexture->Draw(itemRect, clipRect, -1, 0xff000000); // 0x00596140

    return 0;
}
#pragma optimize("", on)
