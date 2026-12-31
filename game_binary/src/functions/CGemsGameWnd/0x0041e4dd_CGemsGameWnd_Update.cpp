#include "CDisplay.h"
#include "CGemsGameWnd.h"
#include "EQPlayer.h"
// 0x0041e4dd CGemsGameWnd::Update
#pragma optimize("y", on)



#include "EQ_Columns.h"
// 0x0041e4dd
void CGemsGameWnd::Update()
{
    unsigned int* pa; unsigned int* pb;
    unsigned int now;
    unsigned int deadline;
    CDisplay* display;
    if (IsPaused != 0) return;
    int s = ActiveSpecial;
    if (s != -1) {
        if (s == 0x67) {
            if (g_pDisplay->GameTimeMs> EventTime) {
                AdvanceToNextWave(); // 0x0041d37f
            }
        } else {
            if (s == 0x15 && g_pDisplay->GameTimeMs> EventTime) {
                int any = 0;
                int col = 0;
                do {
                    if (Board[11][col].BlockType != -1) any = 1;
                    MarkHigherBlocksFalling(col, 0xb); // 0x0041dd38
                    ((EQ_Columns*)this)->ResetColumnCell((EQ_Cell*)&Board[11][col].BlockType);   // 0x004ccf2d: the original calls EQ_Columns' body here
                    col++;
                } while (col < 10);
                if (any) g_pSelf->PlaySoundA(0x63); // 0x0050c23e
            }
            if (g_pDisplay->GameTimeMs> SpecialEndTime) {
                if (NextGem == ActiveSpecial) {
                    ActiveSpecial = -1;
                    NextGem = GetRndBlockImage(); // 0x0041d983
                } else {
                    ActiveSpecial = -1;
                }
            }
        }
    }
    unsigned int timer = g_pDisplay->GameTimeMs;
    if (timer < NextFrameTime) {
        if (NextFrameTime - timer <= 0x140) return;
    } else {
        if (ActiveSpecial == 0x2a) Current.Score--;
        if (GameState == 3) {
            display = g_pDisplay;
            pa = &EventTime; pb = pa + 1;   // EventTime stored as pb[-1] on purpose (measured): EventTime = ..., or *pa = ..., changes the code
            deadline = *pa;
            if ((now = display->GameTimeMs) > deadline || *pa - now > 0x1f40) {
                GameState = 2; pb[-1] = now + 0x7d0; DisplayMode = 1;
            }
        } else if (CurrentGem == -1) {
            GetNextBlock(); // 0x0041dac1
        } else if (GemsDropped >= GemsForLevel) {
            AdvanceToNextWave(); // 0x0041d37f
        } else {
            MoveCurBlock(MoveDirection); // 0x0041dc13
            MakeBlockDrop(CurrentColumn, CurrentRow, 1); // 0x0041e360
            int col2 = 0;
            if (FallingCount > 0) {
                int* colBase = &Board[11][0].Falling;   // colBase[(row - 11) * 40] is Board[row][col2].Falling: an int walker on purpose (measured): Board[row][col2].Falling, or a GemCell* walker, changes the code
                int row = 0xb;
                goto body;
                do {
                    row = 0xb;
body:
                    do {
                        if (colBase[(row - 0xb) * 0x28] != 0 && (row != CurrentRow || col2 != CurrentColumn))
                            MakeBlockDrop(col2, row, 0); // 0x0041e360
                        row--;
                    } while (row >= 0);
                    col2++;
                    colBase += 4;
                } while (col2 < 10);
            }
        }
    }
    SetNextUpdate(); // 0x0041d94c
}
