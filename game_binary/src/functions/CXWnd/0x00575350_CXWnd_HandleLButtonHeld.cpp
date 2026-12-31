// 0x00575350 CXWnd::HandleLButtonHeld (vtable slot 15): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.



#include "CXWnd.h"
#pragma optimize("t", on)

// 0x00575350
int CXWnd::HandleLButtonHeld(int x, int y, unsigned int flags)   // CXWnd vtable 0x005eaa94 slot 15 (0x00575350)
{
    if (ParentWnd)
        return ParentWnd->HandleLButtonHeld(x, y, flags);
    return 0;
}
