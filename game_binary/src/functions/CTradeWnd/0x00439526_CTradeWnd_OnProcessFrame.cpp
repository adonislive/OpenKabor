#include "EQPlayer.h"
#include "CTradeWnd.h"
// 0x00439526 CTradeWnd_OnProcessFrame

#include "CDisplay.h"




int CTradeWnd::OnProcessFrame()   // 0x00439526
{
    if (Activated != 0) {
        CDisplay* display = g_pDisplay;
        unsigned int* pf = &UpdateTime;
        unsigned int timer = display->GameTimeMs;
        if (timer >= *pf) {
            *pf = timer + 500;
            EQPlayer* target = g_pTradeTarget;
            if (target != 0) {
                if (g_pDisplay->PlayerDistance(target, g_pSelf, 1.0f) > // 0x004b1f80
                    g_pTradeTarget->ModelHeightOffset + 20.0f) {
                    Deactivate();
                } else {
                    UpdateTradeDisplay(); // 0x0043971d
                }
            }
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CTradeWnd_opf::g_0x00573490())
}
