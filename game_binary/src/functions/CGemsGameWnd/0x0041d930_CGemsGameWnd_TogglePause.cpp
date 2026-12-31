#include "CGemsGameWnd.h"
#include "EQPlayer.h"
// Verify: python tools/verify.py <addr> <obj> <func_name>

#include "EQMisc.h"

// 0x0041d930 CGemsGameWnd_TogglePause
// MMOBUGS's list's name only (EQClasses.h:2005, void TogglePause(void)); Mac and PPC have no such name. Ours:
// ToggleGamePauseState. It flips the pause (SetPause 0x0041d88a) and updates the display (UpdateDisplay 0x0041e6f2).
// Caller: HandleLButtonUp 0x0041d83b.
void CGemsGameWnd::TogglePause()   // 0x0041d930
{
    SetPause(IsPaused == 0); // 0x0041d88a
    UpdateDisplay(); // 0x0041e6f2
}
