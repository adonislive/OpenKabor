#include "CDisplay.h"

// 0x004cbdd6 EQ_Columns_UpdateColumnBlockFallTimer

#include "EQ_Columns.h"
void EQ_Columns::UpdateColumnBlockFallTimer()   // 0x004cbdd6
{
    int delay = 0x2D - Current.Level * 2;
    if(delay < 2) {
        NextFrameTime = g_pDisplay->GameTimeMs + 2;
        return;
    }
    NextFrameTime = g_pDisplay->GameTimeMs + delay;
}
