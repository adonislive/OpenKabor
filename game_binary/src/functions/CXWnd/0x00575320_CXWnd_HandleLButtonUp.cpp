// 0x00575320 CXWnd::HandleLButtonUp (vtable slot 14): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.



#include "CXWnd.h"
#pragma optimize("t", on)

// 0x00575320
int CXWnd::HandleLButtonUp(int x, int y, unsigned int flags)   // CXWnd vtable 0x005eaa94 slot 14 (0x00575320)
{
    if (ParentWnd)
        return ParentWnd->HandleLButtonUp(x, y, flags);
    return 0;
}
