#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x00596040 CTextureAnimation::SetCurFrame (Mac, MMOBUGS SetCurFrame(int); our earlier name: ResetTimerIfNotBusy): unless the
// animation is a grid, makes the frame current and restarts its time
#pragma optimize("t", on)
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount
#include "CTextureAnimation.h"
void CTextureAnimation::SetCurFrame(int val)   // 0x00596040
{
    if (!Grid) {   // a grid animation keeps the cell SetCurCell gave it
        CurCell = val;
        LastTick = GetTickCount();   // 0x005e3118
    }
}
#pragma optimize("", on)
