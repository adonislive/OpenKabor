
// 0x005753e0 CXWnd::HandleRButtonUp (vtable slot 18): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.
#pragma optimize("gty", on)
#include "CXWnd.h"
// 0x005753e0
int CXWnd::HandleRButtonUp(int x, int y, unsigned int flags) {   // CXWnd vtable 0x005eaa94 slot 18 (0x005753e0)
    if (ParentWnd) return ParentWnd->HandleRButtonUp(x, y, flags);
    return 0;
}
