#include "EQPlayer.h"
// Test harness for CGemsGameWnd_GetNextBlock @ 0x0041dac1
// Target: 299B, ret 0, __thiscall

#include "EQMisc.h"




#include "CGemsGameWnd.h"
void CGemsGameWnd::GetNextBlock()   // 0x0041dac1
{
    GemsDropped++;
    int r1 = RandNbr();
    CurrentRow = 0;
    CurrentColumn = r1 % 10;
    if (Board[CurrentRow][CurrentColumn].BlockType != -1) {
        int r2 = RandNbr();
        CurrentColumn = r2 % 10;
        if (Board[CurrentRow][CurrentColumn].BlockType != -1) {
            GameState = 2;
            DisplayMode = 4;
            CheckForNewHighScore(); // 0x0041de37
            return;
        }
    }
    CurrentGem = NextGem;
    NextGem = GetRndBlockImage(); // 0x0041d983
    Board[CurrentRow][CurrentColumn].BlockType = CurrentGem;
    Board[CurrentRow][CurrentColumn].Falling = 1;
    Board[CurrentRow][CurrentColumn].Replaceable = 0;
    Board[CurrentRow][CurrentColumn].DropCount = -10;
    if (ActiveSpecial == 0x33 && CurrentGem == 0x33) {
        g_pSelf->PlaySoundA(0x6b); // 0x0050c23e
    }
}
