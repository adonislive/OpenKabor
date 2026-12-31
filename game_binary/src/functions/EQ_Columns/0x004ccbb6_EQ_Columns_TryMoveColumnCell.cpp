// 0x004ccbb6 EQ_Columns_TryMoveColumnCell [191B]

#pragma optimize("y", off)


#include "EQ_Columns.h"
int EQ_Columns::TryMoveColumnCell(int sourceX, int sourceY, int targetX, int targetY, int moveContent)   // 0x004ccbb6
{
    if (targetX < 0 || targetY < 0 || targetX >= 10 || targetY >= 12) return 0;

    int targetIdx = targetX + targetY * 10;

    if (Board[targetIdx].Type > -1 &&
        Board[targetIdx].Replaceable == 0) return 0;

    if (moveContent != 0) {
        int sourceIdx = sourceX + sourceY * 10;

        Board[targetIdx].Type = Board[sourceIdx].Type;
        Board[targetIdx].Falling = Board[sourceIdx].Falling;
        Board[targetIdx].Replaceable = Board[sourceIdx].Replaceable;
        Board[targetIdx].OffsetY =
            Board[sourceIdx].OffsetY;

        ResetColumnCell(&Board[sourceIdx]);
    }

    return 1;
}
