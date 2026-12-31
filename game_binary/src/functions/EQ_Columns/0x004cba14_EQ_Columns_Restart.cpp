#include "EQ_Columns.h"

// 0x004cba14 EQ_Columns_Restart
#pragma optimize("y", off)
void EQ_Columns::Restart()   // 0x004cba14
{
    int neg1 = -1;
    SpecialEndTime = 0;
    PreviousGameState = GameState;
    NewHighScoreIndex = neg1;
    ActiveSpecial = neg1;
    Current.Score = 0;
    Current.Level = neg1;
    FallingCount = 0;
    CurrentColumn = 0;
    CurrentRow = 0;
    CurrentGem = neg1;
    NextGem = GetNextBlock(); // 0x004cbe13
    int col = 0;
    do {
        int row = 0;
        do {
            ResetColumnCell(&Board[row * 10 + col]);
        } while(++row < 12);
    } while(++col < 10);
    AdvanceToNextWave(); // 0x004cbad5
    SetPause(0); // 0x004cbd33
    int m = PreviousGameState;
    if(m == 1 || m == 4 || m == 5) {
        GameState = 0;
    }
}
#pragma optimize("", on)
