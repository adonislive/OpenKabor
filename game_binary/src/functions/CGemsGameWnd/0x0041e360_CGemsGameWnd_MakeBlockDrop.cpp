#include "CGemsGameWnd.h"
#include "EQPlayer.h"
// 0x0041e360 CGemsGameWnd_MakeBlockDrop
#pragma optimize("y", off)




#include "EQ_Columns.h"
void CGemsGameWnd::MakeBlockDrop(int x, int y, int update)   // 0x0041e360
{
    int cellIdx;

    if (ActiveSpecial == 5) {
        cellIdx = x + y * 10;
        ++Board[0][cellIdx].DropCount;
    } else {
        cellIdx = x + y * 10;
        Board[0][cellIdx].DropCount += 2;
    }

    if (FastDrop == 0 && update != 0 && ActiveSpecial != 0x33) {
        if (ActiveSpecial == 4)
            Board[0][cellIdx].DropCount += 0xc;
    } else {
        Board[0][cellIdx].DropCount += 0x12;
    }

    if (Board[0][cellIdx].DropCount > 0) {
        int newY = y + 1;
        if (LegalBlockMove(x, y, x, newY, 1)) { // 0x0041dc8b
            Board[newY][x].DropCount = 1 - CellHeight;
            if (update != 0)
                CurrentRow = newY;
            return;
        }

        if (ActiveSpecial == 0x33) {
            if (update != 0 && CurrentGem == 0x33) {
                if (y < 0xb) {
                    ((EQ_Columns*)this)->ResetColumnCell((EQ_Cell*)((int)&Board[0][cellIdx + 10]));   // 0x004ccf2d: the original calls EQ_Columns' body here
                    g_pSelf->PlaySoundA(0x6e); // 0x0050c23e
                    return;
                }
                ((EQ_Columns*)this)->ResetColumnCell((EQ_Cell*)((int)&Board[0][cellIdx]));   // 0x004ccf2d: the original calls EQ_Columns' body here
                g_pSelf->PlaySoundA(0x6e); // 0x0050c23e
            }
        }

        Board[0][cellIdx].DropCount = 0;
        Board[0][cellIdx].Falling = 0;
        if (update != 0) {
            CurrentGem = -1;
            CurrentColumn = 0;
            CurrentRow = 0;
        } else {
            if (--FallingCount < 0)
                FallingCount = 0;
        }
        CheckForMatches(x, y); // 0x0041df66
    }
}
#pragma optimize("", on)
