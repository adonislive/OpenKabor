#include "CXSize.h"
// 0x005a19e0 CComboWnd::GetMinSize (Mac, MMOBUGS), in the out-pointer form of CXWnd's slot 55 (CXWnd::GetMinSize 0x00573d50)
#pragma optimize("t", on)



#include "CComboWnd.h"
#include "CTextureAnimation.h"   // the button's Size
CXSize* CComboWnd::GetMinSize(CXSize* out) const   // 0x005a19e0
{
    CTextureAnimation* btn = ButtonTemplate.Normal;
    if (btn) {
        out->cx = btn->Size.cx;
        out->cy = btn->Size.cy;
    } else {
        out->cx = 0;
        out->cy = 0;
    }
    return out;
}
#pragma optimize("", on)
