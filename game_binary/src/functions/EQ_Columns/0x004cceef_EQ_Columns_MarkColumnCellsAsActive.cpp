
// 0x004cceef EQ_Columns_MarkColumnCellsAsActive

// Try: separate row into two variables to prevent flag reuse
#include "EQ_Columns.h"
void EQ_Columns::MarkColumnCellsAsActive(int col, int row)   // 0x004cceef
{
    int r = row - 1;
    if(r >= 0) {
        for (; r >= 0; r--) {
            if (Board[r * 10 + col].Type != -1) { Board[r * 10 + col].Falling = 1; FallingCount++; }
        }
    }
}
