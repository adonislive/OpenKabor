
#include "CSidlScreenWnd.h"
#pragma optimize("t", on)
// 0x005754a0 CXWnd::HandleWheelButtonDown (vtable slot 21): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.
int CXWnd::HandleWheelButtonDown(int x, int y, unsigned int flags) {   // 0x005754a0 (virtual slot 21; CXWnd vtable 0x005eaa94)
    if (ParentWnd) return ParentWnd->HandleWheelButtonDown(x, y, flags);
    return 0;
}
