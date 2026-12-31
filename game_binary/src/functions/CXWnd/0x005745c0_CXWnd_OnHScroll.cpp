
// 0x005745c0 CXWnd::OnHScroll (Zeal's vtable slot 45, MMOBUGS, Mac OnHScroll(EScrollCode, int)): moves HScrollPos by the code -- 0 / 1
// left 2, 2 / 3 right 2, 4 to pos, 5 / 6 a page (the client width) left / right -- within 0..HScrollMax; 0
// The code is unsigned long, MMOBUGS's EScrollCode (typedef DWORD, EQClasses.h:26); why the name is not used: 0x005744d0.

#pragma optimize("t", on)



#include "CXWnd.h"
// 0x005745c0
int CXWnd::OnHScroll(unsigned long direction, int position)   // CXWnd vtable 0x005eaa94 slot 45 (0x005745c0)
{
    CXRect* r = &GetClientRect();
    int extent = r->right - r->left;
    int newPos;

    if (direction == 0 || direction == 1) {
        HScrollPos = ((HScrollPos - 2) < 0) ? 0 : (HScrollPos - 2);
    }

    if (direction == 2 || direction == 3) {
        int v = HScrollPos + 2;
        if (HScrollMax < v) v = HScrollMax;
        HScrollPos = v;
    }

    if (direction == 4) {
        int p = position < 0 ? 0 : position;
        if (HScrollMax < p) {
            p = HScrollMax;
        }
        HScrollPos = p;
        return 0;
    }
    if (direction == 5) {
        HScrollPos = ((HScrollPos - extent) < 0) ? 0 : (HScrollPos - extent);
        return 0;
    }
    if (direction != 6) return 0;
    newPos = HScrollPos + extent;
    if (HScrollMax < newPos) newPos = HScrollMax;
    HScrollPos = newPos;
    return 0;
}
