
// 0x00573c30 CXWnd::IsReallyVisible (MMOBUGS IsReallyVisible() const): 1 when the window and each parent are visible and no parent
// is minimized. Source shape: the tail call on the parent compiles to the original's loop under the "gty" pragma.
#pragma optimize("gty", on)
#include "CXWnd.h"
bool CXWnd::IsReallyVisible() const {   // 0x00573c30
    if (!IsVisible) return 0;
    CXWnd* p = this->ParentWnd;
    if (!p) return 1;
    if (p->IsMinimized) return 0;
    return p->IsReallyVisible();
}
#pragma optimize("s", on)
