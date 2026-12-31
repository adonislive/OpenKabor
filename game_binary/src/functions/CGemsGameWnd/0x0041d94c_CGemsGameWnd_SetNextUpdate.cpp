#include "CDisplay.h"
#include "CGemsGameWnd.h"

// 0x0041d94c CGemsGameWnd_SetNextUpdate
// MMOBUGS's list's name only (EQClasses.h:2003, void SetNextUpdate(void)); Mac and PPC have no such name. Ours:
// CalculateNextUpdateTime. The next tick: 40 - 1.5 x level ms ahead (at least 2). Callers: AdvanceToNextWave 0x0041d37f,
// SetPause 0x0041d88a, Update 0x0041e4dd.
void CGemsGameWnd::SetNextUpdate()   // 0x0041d94c
{
    int delay = 40 - (int)((float)Current.Level * 1.5f);  // 0x005e4f50
    int t = g_pDisplay->GameTimeMs;  // 0x007f9510
    if (delay < 2) t += 2; else t += delay;
    NextFrameTime = t;
}
