
#include "CXWnd.h"
#pragma optimize("t", on)
// 0x00575440 CXWnd::HandleRButtonUpAfterHeld (vtable slot 20): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.
int CXWnd::HandleRButtonUpAfterHeld(int x, int y, unsigned int flags) {   // CXWnd vtable 0x005eaa94 slot 20 (0x00575440)
    if (ParentWnd) return ParentWnd->HandleRButtonUpAfterHeld(x, y, flags);
    return 0;
}
