#include "CDisplay.h"

// 0x004cbad5 EQ_Columns_AdvanceToNextWave
// PPC names it (AdvanceToNextWave__10EQ_ColumnsFv); Mac has none. Ours was InitializeNewColumnBlock. It scores the finished
// level, raises Current.Level, resets the level's counters and shows the level-up (DisplayMode 3). Callers: Restart 0x004cba14,
// Update 0x004cd581.
#include "EQ_Columns.h"
void EQ_Columns::AdvanceToNextWave()   // 0x004cbad5
{
    if(Current.Level > 0) UpdateScoreBasedOnLevel(2); // 0x004ccde1
    Current.Level++;
    int lv = Current.Level;
    MoveDirection = 0;
    GemsDropped = 0;
    int spd = lv * 2 + 0x32;
    GemsForLevel = spd;
    if(spd > 0x190) GemsForLevel = 0x190;
    GameState = 2;
    DisplayMode = 3;
    UpdateColumnBlockFallTimer(); // 0x004cbdd6
    int t = g_pDisplay->GameTimeMs;
    t += 2000;
    if(ActiveSpecial == 0x82A) {
        EventTime = t;
        if(SpecialEndTime < 4) {
            SpecialEndTime++;
            EventTime = g_pDisplay->GameTimeMs + 0xFA;
            return;
        }
    } else {
        EventTime = t;
    }
    ActiveSpecial = -1;
}
