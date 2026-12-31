
// 0x0041dc8b CGemsGameWnd_LegalBlockMove
// MMOBUGS's list's name only (EQClasses.h:1985, bool LegalBlockMove(int, int, int, int, bool), our signature); Mac and PPC
// have no such name. Ours: CanMoveBlock. Whether the target cell is on the board and free (or replaceable); with the last
// flag it also moves the block there and clears the source cell. Callers: MoveCurBlock 0x0041dc13, MakeBlockDrop 0x0041e360.
#pragma optimize("y", off)

#include "CGemsGameWnd.h"
#include "EQ_Columns.h"
bool CGemsGameWnd::LegalBlockMove(int sourceX, int sourceY, int targetX, int targetY, bool moveBlock)   // 0x0041dc8b
{
    if (targetX < 0 || targetY < 0 || targetX >= 10 || targetY >= 12)
        return false;

    int ti = targetX + targetY * 10;

    if (Cells[ti].BlockType > -1) {
        if (Cells[ti].Replaceable == 0)
            return false;
    }

    if (moveBlock) {
        int sourceIndex = sourceX + sourceY * 10;
        Cells[ti].BlockType = Cells[sourceIndex].BlockType;
        Cells[ti].Falling = Cells[sourceIndex].Falling;
        Cells[ti].Replaceable = Cells[sourceIndex].Replaceable;
        Cells[ti].DropCount = Cells[sourceIndex].DropCount;
        ((EQ_Columns*)this)->ResetColumnCell((EQ_Cell*)&Cells[sourceIndex].BlockType);   // 0x004ccf2d: the original calls EQ_Columns' body here
    }

    return true;
}
#pragma optimize("", on)
