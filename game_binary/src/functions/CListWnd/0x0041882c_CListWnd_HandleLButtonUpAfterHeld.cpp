// 0x0041882c CListWnd::HandleLButtonUpAfterHeld -- slot 16 of CListWnd's vtable 0x005eab90 (also slot 16 of its
// subclass CContextMenu's vtable 0x005e4a24); forwards to slot 14 HandleLButtonUp.
#include "CListWnd.h"

// 0x0041882c
int CListWnd::HandleLButtonUpAfterHeld(int x, int y, unsigned int flags) {
    return HandleLButtonUp(x, y, flags);
}
