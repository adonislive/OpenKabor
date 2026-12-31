#include "CGemsGameWnd.h"

// 0x0041d2ac CGemsGameWnd_Restart (211B, large) - EBP frame
// 0x0041d2ac CGemsGameWnd_Restart
#pragma optimize("y", off)
#include "EQ_Columns.h"
void CGemsGameWnd::Restart()   // 0x0041d2ac
{
    int zero = 0;
    int mode = GameState;
    NewHighScoreIndex = -1;
    Anim = 0.0f;
    ActiveSpecial = -1;
    CurrentGem = -1;
    GameModeCopy = mode;
    ScrollOffset = (int)0xFFFFFF88;
    SpecialEndTime = zero;
    Current.Score = zero;
    Current.Level = zero;
    FallingCount = zero;
    CurrentColumn = zero;
    CurrentRow = zero;
    NextGem = GetRndBlockImage(); // 0x0041d983
    int col = 0;
    int outerCount = 10;
    do {
        int row = 0;
        int innerCount = 12;
        do {
            ((EQ_Columns*)this)->ResetColumnCell((EQ_Cell*)&Board[row][col]);   // 0x004ccf2d: the original calls EQ_Columns' body here
            row++;
        } while (--innerCount);
        col++;
    } while (--outerCount);
    AdvanceToNextWave(); // 0x0041d37f
    SetPause(zero); // 0x0041d88a
    mode = GameModeCopy;
    if (mode == 1 || mode == 4 || mode == 5) {
        GameState = zero;
    }
}
#pragma optimize("", on)
