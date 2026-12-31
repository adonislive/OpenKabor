#include "CComboWnd.h"
// 0x005a16c0 CComboWnd::GetListRect (MMOBUGS): the drop-down list's rect, from the screen rect (GetScreenRect 0x005751c0) and the button's (GetButtonRect 0x005a1910)
#pragma optimize("ta", on)
CXRect CComboWnd::GetListRect() const   // 0x005a16c0
{
    CXRect screenRect = GetScreenRect(); // 0x005751c0
    CXRect buttonRect = GetButtonRect();   // 0x005a1910 (definer's out-pointer form)
    CXRect result;
    int height = screenRect.bottom - screenRect.top;
    result.top = height;
    result.bottom = ListHeight + height;
    result.left = 0;
    result.right = buttonRect.left - screenRect.left;
    return *(CXRect*)&result;
}
#pragma optimize("", on)
