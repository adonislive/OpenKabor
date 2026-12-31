// 0x00596060 CTextureAnimation::GetCurFrame: the cell to show: -1 with no cells, 0 with one; the stored cell for a grid, a paused or
// a timeless animation; otherwise the cell the time since LastTick falls in (one that does not cycle stays on its last)

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);  // 0x005e3118 GetTickCount via import thunk [0x005e3118]

#pragma optimize("t", on)
#include "CTextureAnimation.h"
int CTextureAnimation::GetCurFrame() const   // 0x00596060
{
    int count = Cells.count;
    if (count == 0) {
        return -1;
    }
    if (count == 1) {
        return 0;
    }
    int curCell;
    if (Grid == 1 || TotalTime == 0 || Paused != 0) {
        curCell = CurCell;
    }
    else {
        unsigned int elapsed = GetTickCount() - LastTick; // 0x005e3118
        if (Cycle == 0) {
            curCell = CurCell;
            unsigned int sum = 0;
            if (curCell < count) {
                do {
                    sum = sum + Cells[curCell].Duration;
                    curCell = curCell + 1;
                } while (curCell < count);
            }
            if (elapsed > sum) {
                return count - 1;
            }
        }
        elapsed = elapsed % TotalTime;
        curCell = CurCell;
        while (true) {
            STextureAnimationFrame& cell = Cells[curCell];
            if (elapsed < cell.Duration) break;
            elapsed = elapsed - cell.Duration;
            curCell = curCell + 1;
            if (curCell >= count) {
                curCell = 0;
            }
        }
    }
    return curCell;
}
