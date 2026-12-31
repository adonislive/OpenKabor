#include "CSidlScreenWnd.h"
#include "CXWnd.h"

// 0x00574ec0 CXWnd::HandleWheelMove (Mac HandleWheelMove(CXPoint, int, unsigned int); vtable slot 24): a window without the
// vertical-scroll style passes the wheel on to its parent; otherwise it scrolls up to 12 lines (OnVScroll 0x005744d0, slot 44).
// It keeps (int x, int y, int delta, unsigned int flags): Mac's (CXPoint, int, unsigned int) builds this file and its caller
// CXWndManager::HandleWheelMove 0x0059f1c0 identical but makes CEverQuest::DoMainLoop 0x0053df6e 0x13C6 bytes, not 0x13C9
// (0 of 4).

#pragma optimize("gty", on)

// 0x00574ec0
int CXWnd::HandleWheelMove(int x, int y, int delta, unsigned int flags)   // CXWnd vtable 0x005eaa94 slot 24 (0x00574ec0)
{
    if (!((char)WindowStyleFlags & 1)) {
        CXWnd* child = ParentWnd;
        if (!child) {
            if (!IsType(0xe)) goto done; // 0x00571300
            child = (CXWnd*)((CSidlScreenWnd*)this)->FirstVScrollChild;
            if (!child) goto done;
        }
        return child->HandleWheelMove(x, y, delta, flags);
    }

    if (delta > 0) {
        for (int i = 0; i < 12; i++) {
            if (OnVScroll(0, 0)) goto done;
        }
        return 0;
    }

    if (delta < 0) {
        for (int i = 0; i < 12; i++) {
            if (OnVScroll(2, 0)) goto done;
        }
        return 0;
    }

    return 0;

done:
    return 1;
}
#pragma optimize("", on)
