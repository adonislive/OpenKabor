
// 0x005a0dc0 CXWndManager::IsWindowMovingOrSizing (Mac, MMOBUGS EQClasses.h:5077 bool IsWindowMovingOrSizing(CXWnd*) const; our earlier name: the
// IsWindowActive(int) overload, this function): 1 when the window (0: any window) is the active window and the mode is a move or a resize (1-9)
// Left on purpose (measured): it returns char, not Mac / MMOBUGS's bool: as bool it compiles to 0x70 bytes, not 0x50; with CheckState bool too, 0x50 but other bytes; with CheckState char, 0x60
#include "CXWndManager.h"
#pragma optimize("t", on)
static __forceinline int CheckState(int state) {
    if (state == 1 || state == 2 || state == 3 || state == 4 ||
        state == 5 || state == 6 || state == 7 || state == 8 || state == 9)
        return 1;
    return 0;
}
char CXWndManager::IsWindowMovingOrSizing(CXWnd* wnd) const {   // 0x005a0dc0
    if (wnd != 0 && wnd != ActiveWnd)
        return 0;
    return (char)CheckState(CursorMode);
}
#pragma optimize("", on)
