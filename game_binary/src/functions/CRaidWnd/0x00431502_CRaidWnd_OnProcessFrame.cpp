#include "CDisplay.h"
#include "CRaidWnd.h"
// 0x00431502 CRaidWnd_OnProcessFrame
int CRaidWnd::OnProcessFrame()   // 0x00431502
{
    if (!(int)SidlPiece) return 0;
    int currentTime = g_pDisplay->GameTimeMs;
    if (currentTime - LastUpdateTime > 250) {
        UpdateButtons(); // 0x00431544
        LastUpdateTime = currentTime;
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in ((BaseFrame_02*)this)->g_0x00573490())
}
