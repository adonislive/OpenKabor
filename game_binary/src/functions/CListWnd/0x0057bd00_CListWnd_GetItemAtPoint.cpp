// 0x0057bd00 CListWnd::GetItemAtPoint (Mac, MMOBUGS GetItemAtPoint(CXPoint) const): the row, from FirstVisibleLine on, whose rect
// (GetItemRect 0x0057bb40) holds the point; -1 if none
#include "CListWnd.h"
#include "CXPoint.h"



#pragma optimize("t", on)

// 0x0057bd00
int CListWnd::GetItemAtPoint(CXPoint pt) const {   // 0x0057bd00
    int i = FirstVisibleLine;
    if (i < Lines.count) {
        do {
            CXRect* r = &this->GetItemRect(i, -1);   // 0x0057bb40 (definer returns CXRect by value, const)
            if (pt.x >= r->left && pt.x < r->right && pt.y >= r->top && pt.y < r->bottom) {
                return i;
            }
            i++;
        } while (i < Lines.count);
    }
    return -1;
}
#pragma optimize("", on)
