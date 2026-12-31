#include "CGemsGameWnd.h"

// 0x0041dc13 CGemsGameWnd_MoveCurBlock
// Mac (__ZN12CGemsGameWnd12MoveCurBlockEi), PPC (MoveCurBlock__12CGemsGameWndFi) and MMOBUGS's list (EQClasses.h:1973); ours:
// MoveBlockHorizontally. It moves the falling gem one column (reversed under special 0x28, random under 0x55, not at all
// under 0x33) when the target cell is free (LegalBlockMove 0x0041dc8b). Caller: Update 0x0041e4dd.
#include "EQMisc.h"


void CGemsGameWnd::MoveCurBlock(int moveDir)   // 0x0041dc13
{
    int st = ActiveSpecial;
    if (st == 0x33)
        return;
    if (moveDir == 0 && st != 0x55)
        return;
    if (st == 0x28) {
        moveDir = -moveDir;
    } else if (st == 0x55) {
        int r = RandNbr() % 5;
        if (r < 0 || r > 1)
            moveDir = 1;
        else
            moveDir = -1;
    }
    int curX = CurrentColumn;
    int newX = curX + moveDir;
    int curY = CurrentRow;
    if (LegalBlockMove(curX, curY, newX, curY, 1)) // 0x0041dc8b
        CurrentColumn = newX;
    MoveDirection = 0;
}
