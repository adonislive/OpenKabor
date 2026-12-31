
// 0x005744d0 CXWnd::OnVScroll (Zeal's vtable slot 44, MMOBUGS, Mac OnVScroll(EScrollCode, int)): moves VScrollPos by the code -- 0 / 1
// up 2, 2 / 3 down 2, 4 to pos, 5 / 6 a page (the client height) up / down -- within 0..VScrollMax; 0
// The code is unsigned long, MMOBUGS's EScrollCode (typedef DWORD, EQClasses.h:26). Left on purpose (measured): the name
// EScrollCode added to CXWnd.h, as enum or typedef, makes the CTrackingWnd ctor 0x00437f45 0x352 bytes, not 0x350.

#pragma optimize("t", on)



#include "CXWnd.h"
// 0x005744d0
int CXWnd::OnVScroll(unsigned long direction, int position)   // CXWnd vtable 0x005eaa94 slot 44 (0x005744d0)
{
    CXRect* r = &GetClientRect();
    int extent = r->bottom - r->top;
    int newPos;

    if (direction == 0 || direction == 1) {
        VScrollPos = ((VScrollPos - 2) < 0) ? 0 : (VScrollPos - 2);
    }

    if (direction == 2 || direction == 3) {
        int v = VScrollPos + 2;
        if (VScrollMax < v) v = VScrollMax;
        VScrollPos = v;
    }

    if (direction == 4) {
        int p = position < 0 ? 0 : position;
        if (VScrollMax < p) {
            p = VScrollMax;
        }
        VScrollPos = p;
        return 0;
    }
    if (direction == 5) {
        VScrollPos = ((VScrollPos - extent) < 0) ? 0 : (VScrollPos - extent);
        return 0;
    }
    if (direction != 6) return 0;
    newPos = VScrollPos + extent;
    if (VScrollMax < newPos) newPos = VScrollMax;
    VScrollPos = newPos;
    return 0;
}
