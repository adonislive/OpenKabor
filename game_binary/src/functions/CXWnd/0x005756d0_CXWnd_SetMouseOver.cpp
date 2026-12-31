
// 0x005756d0 CXWnd::SetMouseOver (Mac SetMouseOver(bool)): sets IsMouseOver and passes a set flag on up to the parent. It returns
// its argument: MMOBUGS's void return compiles to other bytes (measured).
#pragma optimize("t", on)
#include "CXWnd.h"
char CXWnd::SetMouseOver(bool val)   // 0x005756d0
{
    IsMouseOver = val;
    if (val) {
        CXWnd* p = ParentWnd;
        if (p)
            return p->SetMouseOver(val);
    }
    return val;
}
