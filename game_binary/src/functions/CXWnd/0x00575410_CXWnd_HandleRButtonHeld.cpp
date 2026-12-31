
#include "CXWnd.h"
#pragma optimize("t", on)
// 0x00575410 CXWnd::HandleRButtonHeld (vtable slot 19): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.
int CXWnd::HandleRButtonHeld(int x, int y, unsigned int flags) {   // CXWnd vtable 0x005eaa94 slot 19 (0x00575410)
    if (ParentWnd) return ParentWnd->HandleRButtonHeld(x, y, flags);
    return 0;
}
