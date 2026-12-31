// 0x005752f0 CXWnd::HandleLButtonDown (vtable slot 13): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.



#include "CXWnd.h"
#pragma optimize("t", on)

// 0x005752f0
int CXWnd::HandleLButtonDown(int x, int y, unsigned int flags)   // CXWnd vtable 0x005eaa94 slot 13 (0x005752f0)
{
    if (ParentWnd)
        return ParentWnd->HandleLButtonDown(x, y, flags);
    return 0;
}
