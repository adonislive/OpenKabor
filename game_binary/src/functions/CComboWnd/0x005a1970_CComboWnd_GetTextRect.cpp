#include "CComboWnd.h"
#include "CTextureFont.h"
// 0x005a1970 CComboWnd::GetTextRect (Mac, MMOBUGS)
// the client rect (slot 54) left of the button (GetButtonRect 0x005a1910), one font height (CTextureFont::GetHeight 0x005a4930) high
// Text.top = clientRect.top + ((clientHeight - fontHeight) / 2) signed

#pragma optimize("t", on)




CXRect CComboWnd::GetTextRect() const   // 0x005a1970
{
    CXRect client = GetClientRect();
    client.right = ((CXRect*)&GetButtonRect())->left;   // 0x005a1910
    int fontHeight = FontPointer->GetHeight();
    client.top = client.top + ((client.bottom - client.top) - fontHeight) / 2;
        return client;
}

#pragma optimize("", on)
