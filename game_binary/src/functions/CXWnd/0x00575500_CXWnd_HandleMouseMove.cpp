
#include "CSidlScreenWnd.h"
#pragma optimize("t", on)
// 0x00575500 CXWnd::HandleMouseMove (vtable slot 23): the parent's, else 0. Its (int, int, unsigned int) stays: CXWnd.h's slot 13 note.
int CXWnd::HandleMouseMove(int x, int y, unsigned int flags) {   // 0x00575500 (virtual slot 23; CXWnd vtable 0x005eaa94)
    if (ParentWnd) return ParentWnd->HandleMouseMove(x, y, flags);
    return 0;
}
