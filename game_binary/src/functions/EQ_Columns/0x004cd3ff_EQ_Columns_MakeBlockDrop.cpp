#include "EQPlayer.h"
// 0x004cd3ff EQ_Columns_MakeBlockDrop
// Mac (__ZN10EQ_Columns13MakeBlockDropEiii) and PPC name it, the same signature; ours was UpdateColumnCellPosition. It moves a
// falling cell down and, once it lands, checks for matches (CheckForMatches 0x004ccfc4). Caller: Update 0x004cd581.



#include "EQ_Columns.h"
void EQ_Columns::MakeBlockDrop(int columnX, int columnY, int isActiveBlock)   // 0x004cd3ff
{
    int cellIndex;
    int* cellPtr;

    if (ActiveSpecial == 0x7e8) {
        cellIndex = columnX + columnY * 10;
        Board[cellIndex].OffsetY += 1;
    } else {
        cellIndex = columnX + columnY * 10;
        Board[cellIndex].OffsetY += 2;
    }
    cellPtr = &Board[cellIndex].OffsetY;

    if (FastDrop == 0 && isActiveBlock != 0 &&
        ActiveSpecial != 0x7e3) {
        if (ActiveSpecial == 0x806) {
            *cellPtr += 0xc;
        }
    } else {
        *cellPtr += 0x12;
    }

    if (*cellPtr > 0) {
        int targetY = columnY + 1;
        int moveResult = TryMoveColumnCell(columnX, columnY, columnX, targetY, 1); // 0x004ccbb6
        if (moveResult != 0) {
            Board[columnX + targetY * 10].OffsetY = 1 - CellHeight;
            if (isActiveBlock != 0) {
                CurrentRow = targetY;
            }
        } else {
            if (ActiveSpecial == 0x7e3 && isActiveBlock != 0 &&
                CurrentGem == 0x7e3) {
                if (columnY < 0xb) {
                    ResetColumnCell(&Board[cellIndex + 10]);
                    g_pSelf->PlaySoundA(0x6e); // 0x0050c23e
                    return;
                }
                ResetColumnCell(&Board[cellIndex]);
                g_pSelf->PlaySoundA(0x6e); // 0x0050c23e
            }
            *cellPtr = 0;
            Board[cellIndex].Falling = 0;
            if (isActiveBlock != 0) {
                CurrentGem |= -1;
                CurrentColumn = 0;
                CurrentRow = 0;
            } else {
                int* p = (int*)&FallingCount;
                *p -= 1;
                if (*p < 0) {
                    FallingCount = 0;
                }
            }
            CheckForMatches(columnX, columnY); // 0x004ccfc4
        }
    }
}
