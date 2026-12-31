#include "CDisplay.h"

// 0x004cbd33 EQ_Columns_SetPause
// PPC names it (SetPause__10EQ_ColumnsFi, the same signature); Mac has none. Ours was SetGamePauseState. It stores Paused and
// saves or restores the special's time left. Callers: Restart 0x004cba14, Deactivate 0x004cbd20, ProcessButton 0x004cc731.


#include "EQ_Columns.h"
void EQ_Columns::SetPause(int paused)   // 0x004cbd33
{
    Paused = paused;
    if (!paused) {
        UpdateColumnBlockFallTimer(); // 0x004cbdd6
        EventTime = g_pDisplay->GameTimeMs + 2000;
        int mode = ActiveSpecial;
        if (mode == -1) goto done;
        if (mode == 0x82A) goto done;
        SpecialEndTime = g_pDisplay->GameTimeMs + SpecialTimeLeft;
    } else {
        int mode = ActiveSpecial;
        if (mode == -1) goto done;
        if (mode == 0x82A) goto done;
        int remaining = SpecialEndTime - g_pDisplay->GameTimeMs;
        SpecialTimeLeft = remaining;
        if ((unsigned int)remaining > 24000) SpecialTimeLeft = 12000;
    }
done:
    MoveDirection = 0;
    FastDrop = 0;
}
