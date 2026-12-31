
#include "CSidlScreenWnd.h"
#pragma optimize("t", on)
// 0x005754d0 CXWnd::HandleWheelButtonUp (vtable slot 22): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.
int CXWnd::HandleWheelButtonUp(int x, int y, unsigned int flags) {   // 0x005754d0 (virtual slot 22; CXWnd vtable 0x005eaa94)
    if (ParentWnd) return ParentWnd->HandleWheelButtonUp(x, y, flags);
    return 0;
}
