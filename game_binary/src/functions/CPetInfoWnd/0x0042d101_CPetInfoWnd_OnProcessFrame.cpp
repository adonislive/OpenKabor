#include "CPetInfoWnd.h"

// 0x0042d101 CPetInfoWnd_OnProcessFrame
#include "CDisplay.h"

int CPetInfoWnd::OnProcessFrame()   // 0x0042d101
{
    unsigned int timer = g_pDisplay->GameTimeMs;
    if ((int)(timer - LastUpdateTime) > 250) {
        Update(); // 0x0042cd31
        LastUpdateTime = timer;
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CXWnd_gpf::g_0x00573490())
}
