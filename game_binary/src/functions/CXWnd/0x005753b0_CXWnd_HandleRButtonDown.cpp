
// 0x005753b0 CXWnd::HandleRButtonDown (vtable slot 17): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.
#pragma optimize("gty", on)
#include "CXWnd.h"
// 0x005753b0
int CXWnd::HandleRButtonDown(int x, int y, unsigned int flags) {   // CXWnd vtable 0x005eaa94 slot 17 (0x005753b0)
    if (ParentWnd) return ParentWnd->HandleRButtonDown(x, y, flags);
    return 0;
}
#pragma optimize("s", on)
