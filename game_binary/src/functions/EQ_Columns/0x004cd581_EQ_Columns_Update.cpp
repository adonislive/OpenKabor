#include "CDisplay.h"
#include "EQPlayer.h"
// 0x004cd581 EQ_Columns_Update -- SOLVED.
// The last byte was block 8's global load: `a1` (mov eax,[0x7f9510], 5B) where the original has
// `8b 0d` (mov ecx,..., 6B).  It is not a global-load lever at all -- it falls out of the ADDRESS
// GROUP: the original roots the m88c READ and
// the m88c STORE at one pointer, so c2 materialises the base once -- access #1 emits absolute
// `mov edx,[esi+0x88c]`, then `lea eax,[esi+0x88c]`, then access #2 emits `mov [eax],ecx`.  The lea
// occupies EAX across the global's live range, which demotes the global to ECX and costs the byte.
// A single pointer local folds (c1 rewrites `p+C` back to `this+K+C`); the fold is defeated by an
// ALIASED PAIR -- `pb = pa + 1` with the store written `pb[-1]` -- which keeps the base as a real
// value while emitting the identical bytes.


#include "EQ_Columns.h"
void EQ_Columns::Update()   // 0x004cd581
{
    unsigned int* pa; unsigned int* pb;
    int column;
    EQ_Cell* boardCell;
    int row;
    int rowNext;
    int col;
    int zero;
    EQ_Cell* cell;
    EQ_Cell* rowbase;
    int activeSpecial;
    unsigned int now;
    int occupied;
    unsigned int stamp;
    CDisplay* display;

    if (Paused == 0) {
    activeSpecial = ActiveSpecial;
    if (activeSpecial != -1) {
        if (activeSpecial == 0x82a) {
            if (g_pDisplay->GameTimeMs > EventTime) { AdvanceToNextWave(); } // 0x004cbad5
        } else {
            if (activeSpecial == 0x7e6 && g_pDisplay->GameTimeMs > EventTime) {
                occupied = 0; column = 0; boardCell = &Board[110];
                do {
                    if (boardCell->Type != -1) { occupied = 1; }
                    MarkColumnCellsAsActive(column, 0xb); ResetColumnCell(boardCell); // 0x004cceef
                    column++; boardCell++;
                } while (column < 10);
                if (occupied) { g_pSelf->PlaySoundA(0x63); } // 0x0050c23e
            }
            if (g_pDisplay->GameTimeMs > SpecialEndTime) { ActiveSpecial = -1; }
        }
    }

    if (g_pDisplay->GameTimeMs < NextFrameTime) {
        if (NextFrameTime - g_pDisplay->GameTimeMs <= 0x168) { return; }
    } else {
        if (ActiveSpecial == 0x801) { Current.Score -= 1; }
        if (GameState == 3) {
            display = g_pDisplay;
            pa = &EventTime; pb = pa + 1;   // on purpose: the aliased pair of the note at the top -- pb[-1] below is EventTime (pb = &SpecialEndTime); one alias (pb = pa, *pb = ...) lets c1 fold the base and the code comes out 4 bytes shorter (measured)
            stamp = *pa;
            if ((now = display->GameTimeMs) > stamp || *pa - now > 0x1f40) {
                GameState = 2; pb[-1] = now + 0x7d0; DisplayMode = 1;
            }
        } else if (CurrentGem == -1) {
            SpawnNewBlock(); // 0x004cc9db
        } else if (GemsDropped >= GemsForLevel) {
            AdvanceToNextWave(); // 0x004cbad5
        } else {
            ProcessMoveCurBlock(MoveDirection); // 0x004ccb37
            MakeBlockDrop(CurrentColumn, CurrentRow, 1); // 0x004cd3ff
            zero = 0;
            if (FallingCount > zero) {
                col = zero;
                rowbase = &Board[110];   // on purpose: two stepped pointers over Board (rowbase the bottom row, cell up a column, 10 cells a row);
                                         // the index form Board[row * 10 + col].Falling compiles differently (measured)
                for (; col < 10; col++, rowbase++) {
                    cell = rowbase;
                    row = 0xb;
                    do {
                        if (cell->Falling != 0 &&
                            (row != CurrentRow || col != CurrentColumn)) {
                            MakeBlockDrop(col, row, 0); // 0x004cd3ff
                        }
                        cell -= 10;
                        rowNext = row - 1;
                        row = rowNext;
                    } while (rowNext >= 0);
                }
            }
        }
    }
    UpdateColumnBlockFallTimer(); // 0x004cbdd6
    }
}
