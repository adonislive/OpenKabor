#include "CDisplay.h"
#include "CGemsGameWnd.h"

// 0x0041d37f CGemsGameWnd_AdvanceToNextWave
// PPC (AdvanceToNextWave__12CGemsGameWndFv) and MMOBUGS's list (EQClasses.h:1988); Mac has no such name. Ours: StartNewRound.
// It scores the wave just played (DoMatchScore 0x0041d432), raises the level and its gem count, shows the wave banner (game
// state 2, display mode 3) and sets the next update (SetNextUpdate 0x0041d94c). Callers: Restart 0x0041d2ac,
// Update 0x0041e4dd (two calls).


void CGemsGameWnd::AdvanceToNextWave()   // 0x0041d37f
{
    if (Current.Level > 0)
        DoMatchScore(2); // 0x0041d432
    (Current.Level)++;
    int level = Current.Level;
    MoveDirection = 0;
    GemsDropped = 0;
    int speed = level * 2 + 0x32;
    GemsForLevel = speed;
    if (speed > 0x190)
        GemsForLevel = 0x190;
    GameState = 2;
    DisplayMode = 3;
    SetNextUpdate(); // 0x0041d94c
    int t = g_pDisplay->GameTimeMs;
    EventTime = t + 2000;
    if (ActiveSpecial == 0x67 && SpecialEndTime < 4) {
        SpecialEndTime++;
        EventTime = g_pDisplay->GameTimeMs + 0xFA;
    } else {
        ActiveSpecial = -1;
    }
}
