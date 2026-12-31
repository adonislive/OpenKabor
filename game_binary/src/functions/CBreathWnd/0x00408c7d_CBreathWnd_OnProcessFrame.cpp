#include "EQ_PC.h"
#include "EQ_Character.h"
#include "CBreathWnd.h"
#include "CDisplay.h"


#include "CXWnd.h"


// 0x00408c7d CBreathWnd_OnProcessFrame
int CBreathWnd::OnProcessFrame()   // 0x00408c7d
{
    CXWnd::OnProcessFrame();   // 0x00573490 (direct call to the base version)
    if (!Activated)
        return 0;
    if (g_pDisplay->GameTimeMs <= LastTimer + 500)   // compared unsigned, as eqgame does
        return 0;
    int canBreathe = (unsigned char)g_pCharInfo->CanIBreathe(); // 0x004c0dab
    int notVisible = (IsVisible == 0);
    int notBreathing = (canBreathe == 0);
    if (notBreathing & notVisible) {
        Show(1, 1);
    } else if (canBreathe == 1 && IsVisible) {
        Show(0, 1);
    }
    LastTimer = g_pDisplay->GameTimeMs;
    return 0;
}
