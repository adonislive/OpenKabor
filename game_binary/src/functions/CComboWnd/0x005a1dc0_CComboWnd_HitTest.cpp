#include "CComboWnd.h"
#include "CListWnd.h"
// 0x005a1dc0 CComboWnd::HitTest (Mac, MMOBUGS; our earlier name: checkHitTestWithBounds)





#pragma optimize("t", on)
#include "CXWnd.h"
#include "CXPoint.h"
// 0x005a1dc0 (the real virtual, so the vtable slot reaches it)
int CComboWnd::HitTest(CXPoint pt, int* pUIElement) const   // 0x005a1dc0
{
    CListWnd* child = ListWnd;
    if (child->IsVisible) {
        CXRect* r = &child->GetClientRect();
        if (pt.x >= r->left && pt.x < r->right && pt.y >= r->top && pt.y < r->bottom) {
            *pUIElement = 2;
            return 0;
        }
    }
    return CXWnd::HitTest(pt, pUIElement);   // 0x00571360 (the CXWnd member, called directly)
}
#pragma optimize("", on)
