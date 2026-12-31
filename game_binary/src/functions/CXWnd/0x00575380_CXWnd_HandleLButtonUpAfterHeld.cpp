// 0x00575380 CXWnd::HandleLButtonUpAfterHeld (vtable slot 16): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.



#include "CXWnd.h"
#pragma optimize("t", on)

// 0x00575380
int CXWnd::HandleLButtonUpAfterHeld(int x, int y, unsigned int flags)   // CXWnd vtable 0x005eaa94 slot 16 (0x00575380)
{
    if (ParentWnd)
        return ParentWnd->HandleLButtonUpAfterHeld(x, y, flags);
    return 0;
}
