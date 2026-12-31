#include "CDisplay.h"
#include "CGemsGameWnd.h"

// 0x0041d88a CGemsGameWnd_SetPause
// PPC (SetPause__12CGemsGameWndFb) and MMOBUGS's list (EQClasses.h:2004, bool); Mac has no such name. Ours: SetGamePauseState.
// It pauses or resumes, keeping the special mode's time left, and updates the display (UpdateDisplay 0x0041e6f2). Callers:
// Deactivate 0x0041d28e, Restart 0x0041d2ac, TogglePause 0x0041d930. EQ_Columns::SetPause 0x004cbd33
// is the older overlay's own (PPC's name; ours there was SetGamePauseState too).


void CGemsGameWnd::SetPause(bool isPaused)   // 0x0041d88a (bool: PPC, MMOBUGS's list; ours was char)
{
    IsPaused = isPaused;
    if (!isPaused) {
        SetNextUpdate(); // 0x0041d94c
        EventTime = g_pDisplay->GameTimeMs + 0x7D0;
        int gt = ActiveSpecial;
        if (gt != -1 && gt != 0x67) {
            SpecialEndTime = SpecialTimeLeft + g_pDisplay->GameTimeMs;
        }
    } else {
        int gt = ActiveSpecial;
        if (gt != -1 && gt != 0x67) {
            int remaining = SpecialEndTime - g_pDisplay->GameTimeMs;
            SpecialTimeLeft = remaining;
            if ((unsigned int)remaining > 0x5DC0)
                SpecialTimeLeft = 0x2EE0;
        }
    }
    MoveDirection = 0;
    FastDrop = 0;
    UpdateDisplay(); // 0x0041e6f2
}
