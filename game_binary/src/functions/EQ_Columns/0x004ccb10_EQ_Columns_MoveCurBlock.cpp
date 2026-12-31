
// 0x004ccb10 EQ_Columns_MoveCurBlock
// Mac (__ZN10EQ_Columns12MoveCurBlockEi) and PPC name it, the same signature; ours was EQ_Colums_SetColumnState. It stores the
// requested move: 1000 sets FastDrop, anything else is the direction. Caller: ExecuteCmd 0x0054050c (the key commands).
#include "EQ_Columns.h"
void EQ_Columns::MoveCurBlock(int columnState)   // 0x004ccb10
{
    if (columnState == 1000) {
        *((int*)&FastDrop) = 1;
    } else {
        *((int*)&FastDrop) = 0;
        *((int*)&MoveDirection) = columnState;
    }
}
