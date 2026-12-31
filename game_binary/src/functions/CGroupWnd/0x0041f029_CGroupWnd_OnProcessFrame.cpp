// CGroupWnd - C++ recovery
#include "CXWnd.h"
#include "CGroupWnd.h"
#include "CDisplay.h"

// 0x0041f029 CGroupWnd::OnProcessFrame
// 0x0041f029 (was the stand-in CGroupWnd_pf::OnProcessFrame -- the real virtual, so the vtable slot reaches it)
int CGroupWnd::OnProcessFrame()
{
    unsigned int timer = g_pDisplay->GameTimeMs;
    if ((int)(timer - LastUpdateTime) > 250) {
        UpdateButtons(); // 0x0041f06e
        LastUpdateTime = timer;
    }
    return CXWnd::OnProcessFrame();   // 0x00573490
}
