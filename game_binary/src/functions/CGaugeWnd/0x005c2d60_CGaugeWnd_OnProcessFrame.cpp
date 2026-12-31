#include "CXWnd.h"
#include "CGaugeWnd.h"
// 0x005c2d60 CGaugeWnd::OnProcessFrame (Mac, MMOBUGS EQClasses.h:1962): when visible, updates the tooltip (SpecialToolTip 0x005c2d80);
// then the CXWnd part (CXWnd::OnProcessFrame 0x00573490)
#pragma optimize("gty", on)
// 0x005c2d60 (the real virtual, so the vtable slot reaches it)
int CGaugeWnd::OnProcessFrame() {
    if (IsVisible)
        SpecialToolTip(); // 0x005c2d80
    return CXWnd::OnProcessFrame();   // 0x00573490
}
#pragma optimize("s", on)
