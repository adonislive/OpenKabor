// 0x00573c80 CXWnd::GetChildWndAt (MMOBUGS, Mac GetChildWndAt(CXPoint) const): the deepest shown child (no style 0x8000) whose
// HitTest (slot 51, 0x00571360) at pt gives a piece other than 0 / 1; 0 when minimized or none

#pragma optimize("gty", on)

struct CXPoint {
    int x;
    int y;
};


#include "CXWnd.h"

CXWnd* CXWnd::GetChildWndAt(CXPoint pt) const   // 0x00573c80
{
    char minimized = IsMinimized;
    CXWnd* result = 0;
    if (minimized) return 0;
    CXWnd* child = GetFirstChildWnd(); // 0x00573d10
    while (child) {
        if ((child->WindowStyleFlags & 0x8000) == 0 && child->IsVisible) {
            int hit = 0;
            child->HitTest(pt, &hit);
            if (hit != 0 && hit != 1) {
                result = child;
                CXWnd* sub = child->GetChildWndAt(pt);   // 0x00573c80
                if (sub) result = sub;
            }
        }
        child = child->GetNextSib(); // 0x00573d30
    }
    return result;
}
