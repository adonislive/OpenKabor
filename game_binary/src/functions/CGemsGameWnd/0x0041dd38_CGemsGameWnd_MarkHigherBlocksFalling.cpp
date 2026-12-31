#include "CGemsGameWnd.h"

// 0x0041dd38 CGemsGameWnd_MarkHigherBlocksFalling
// MMOBUGS's list's name only (EQClasses.h:1998, void MarkHigherBlocksFalling(int, int)); Mac and PPC have no such name. Ours:
// MarkCellsAboveAsDropping. It marks every block above the cell as falling and counts it. Callers: ProcessMatches 0x0041dee4,
// Update 0x0041e4dd.
void CGemsGameWnd::MarkHigherBlocksFalling(int col, int row)   // 0x0041dd38
{
    for (int r = row - 1; r >= 0; r--) {
        if (Board[r][col].BlockType != -1) { Board[r][col].Falling = 1; FallingCount++; }
    }
}
