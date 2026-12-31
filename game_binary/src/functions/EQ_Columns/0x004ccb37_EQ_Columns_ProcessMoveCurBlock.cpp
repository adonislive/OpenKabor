
// 0x004ccb37 EQ_Columns_ProcessMoveCurBlock
// PPC names it (ProcessMoveCurBlock__10EQ_ColumnsFi, the same signature); Mac has none. Ours was MoveColumnBlockHorizontally. It
// carries out the move MoveCurBlock 0x004ccb10 stored, reversed, randomised or blocked by the active special. Caller: Update
// 0x004cd581.
#include "EQMisc.h"
#include "EQ_Columns.h"
void EQ_Columns::ProcessMoveCurBlock(int moveDir)   // 0x004ccb37
{
    int state = ActiveSpecial;
    if(state == 0x7E3) return;
    if(!moveDir && state != 0x849) return;
    if(state == 0x80B) {
        moveDir = -moveDir;
    } else if(state == 0x849) {
        int r = RandNbr() % 5;
 // g_0x004f3662_rn
        if(r < 0 || r > 1)
            moveDir = 1;
        else
            moveDir = -1;
    }
    int newPos = CurrentColumn + moveDir;
    if(TryMoveColumnCell(CurrentColumn, CurrentRow, newPos, CurrentRow, 1)) // 0x004ccbb6
        CurrentColumn = newPos;
    MoveDirection = 0;
}
