#include "CXSize.h"
#include "CComboWnd.h"
#include "CTextureAnimation.h"   // the button's Size
// 0x005a1910 CComboWnd::GetButtonRect (MMOBUGS): the right end of the client rect, as wide as the button's Normal animation

// (local struct CXRect: now CXRect.h)



#pragma optimize("t", on)
CXRect CComboWnd::GetButtonRect() const   // 0x005a1910
{
    CXRect rect = GetClientRect();
    CTextureAnimation* btn = ButtonTemplate.Normal;
    if (btn) {
        CXSize sz = btn->Size;
        rect.left = rect.right - sz.cx;
    }
        return rect;
}
#pragma optimize("", on)
