#include "EQPlayer.h"
// 0x004cc9db EQ_Columns_SpawnNewBlock

#include "EQMisc.h"




#include "EQ_Columns.h"
void EQ_Columns::SpawnNewBlock()   // 0x004cc9db
{
    GemsDropped++;
    CurrentColumn = RandNbr() % 10;
    CurrentRow = 0;
    if (Board[CurrentRow * 10 + CurrentColumn].Type != -1) {
        CurrentColumn = RandNbr() % 10;
        if (Board[CurrentRow * 10 + CurrentColumn].Type != -1) {
            GameState = 2;
            DisplayMode = 4;
            CheckForNewHighScore(); // 0x004ccd3c
            return;
        }
    }
    CurrentGem = NextGem;
    NextGem = GetNextBlock(); // 0x004cbe13
    Board[CurrentRow * 10 + CurrentColumn].Type = CurrentGem;
    Board[CurrentRow * 10 + CurrentColumn].Falling = 1;
    Board[CurrentRow * 10 + CurrentColumn].Replaceable = 0;
    Board[CurrentRow * 10 + CurrentColumn].OffsetY = -10;
    if (ActiveSpecial == 0x7e3 && CurrentGem == 0x7e3) {
        g_pSelf->PlaySoundA(0x6b); // 0x0050c23e
    }
}
