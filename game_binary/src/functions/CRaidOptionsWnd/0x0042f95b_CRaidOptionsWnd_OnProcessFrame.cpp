#include "CDisplay.h"
#include "CRaidOptionsWnd.h"

// 0x0042f95b CRaidOptionsWnd_OnProcessFrame
// thiscall: this in ECX -> EBX
// Pattern: timer-gated frame update, calls CXWnd_OnProcessFrame at end



int CRaidOptionsWnd::OnProcessFrame()   // 0x0042f95b
{
    if (!(int)SidlPiece) return 0;
    int* p = (int*)&LastUpdateTime;
    int currentTime = g_pDisplay->GameTimeMs;
    if (currentTime - *p > 0xfa) {
        UpdateComponents(); // 0x0042f99d
        *p = currentTime;
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in ((stub_0x0042f95b_v*)this)->g_0x00573490())
}
