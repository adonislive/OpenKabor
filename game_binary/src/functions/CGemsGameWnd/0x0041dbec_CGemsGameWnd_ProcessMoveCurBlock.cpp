
// 0x0041dbec CGemsGameWnd_ProcessMoveCurBlock
// PPC (ProcessMoveCurBlock__12CGemsGameWndFi) and MMOBUGS's list (EQClasses.h:2000); Mac has no such name. Ours:
// HandleGemsGameInput (label CGemsGameWnd_Colums_SetColumnState). 1000 sets fast drop; any other value clears it and is the
// move direction. Caller: ExecuteCmd 0x0054050c (the movement keys, five calls).
#include "CGemsGameWnd.h"
void CGemsGameWnd::ProcessMoveCurBlock(int columnState)   // 0x0041dbec
{
    if (columnState == 1000) {
        FastDrop = 1;
    } else {
        FastDrop = 0;
        MoveDirection = columnState;
    }
}
