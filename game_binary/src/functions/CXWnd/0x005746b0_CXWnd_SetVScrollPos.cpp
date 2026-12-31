
#include "CXWnd.h"
#pragma optimize("t", on)
// 0x005746b0 CXWnd::SetVScrollPos (Zeal's vtable slot 60, MMOBUGS, Mac SetVScrollPos(int)): VScrollPos = pos within 0..VScrollMax;
// returns the old position
int CXWnd::SetVScrollPos(int requestedPosition)   // CXWnd vtable 0x005eaa94 slot 60 (0x005746b0)
{
    int previousPosition = VScrollPos;
    int absolutePosition = requestedPosition < 0 ? 0 : requestedPosition;
    if (VScrollMax < absolutePosition) {
        VScrollPos = VScrollMax;
    } else {
        VScrollPos = absolutePosition;
    }
    return previousPosition;
}
