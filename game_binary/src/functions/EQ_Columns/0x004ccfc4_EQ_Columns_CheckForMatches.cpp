// 0x004ccfc4 EQ_Columns_CheckForMatches
// Mac (__ZN10EQ_Columns15CheckForMatchesEii) and PPC name it, the same signature; ours was CheckAndProcessMatchingCells. It
// collects the run of the cell's gem through (col, row) in each direction and hands each to ProcessMatches 0x004ccf42. Caller:
// MakeBlockDrop 0x004cd3ff.
// transcribed from solved twin 0x0041df66 CGemsGameWnd_CheckForMatches



#include "EQ_Columns.h"
void EQ_Columns::CheckForMatches(int col, int row)   // 0x004ccfc4
{
    int found = 0;
    EQ_Cell* center = &Board[row * 10 + col];

    if (center->Type >= 1) {
        int type;
        int count;
        int r, c;
        int n;

        // ===== Direction 1: vertical =====
        for (n = 0; n < 22; n++) { Matches[n].Cell = 0; Matches[n].Col = 0; Matches[n].Row = 0; }
        type = center->Type;
        Matches[0].Cell = center;
        count = 1;
        Matches[0].Col = col;
        Matches[0].Row = row;
        for (r = row + 1; r < 12; r++) {
            if (Board[r * 10 + col].Type != type) break;
            Matches[count].Cell = &Board[r * 10 + col];
            Matches[count].Col = col;
            Matches[count].Row = r;
            count++;
        }
        for (r = row - 1; r >= 0; r--) {
            if (Board[r * 10 + col].Type != type) break;
            Matches[count].Cell = &Board[r * 10 + col];
            Matches[count].Col = col;
            Matches[count].Row = r;
            count++;
        }
        ProcessMatches(count); // 0x004ccf42
        if (count > 2) found = 1;

        // ===== Direction 2: horizontal =====
        for (n = 0; n < 22; n++) { Matches[n].Cell = 0; Matches[n].Col = 0; Matches[n].Row = 0; }
        count = 1;
        Matches[0].Cell = center;
        Matches[0].Col = col;
        Matches[0].Row = row;
        for (c = col + 1; c < 10; c++) {
            if (Board[row * 10 + c].Type != type) break;
            Matches[count].Cell = &Board[row * 10 + c];
            Matches[count].Col = c;
            Matches[count].Row = row;
            count++;
        }
        for (c = col - 1; c >= 0; c--) {
            if (Board[row * 10 + c].Type != type) break;
            Matches[count].Cell = &Board[row * 10 + c];
            Matches[count].Col = c;
            Matches[count].Row = row;
            count++;
        }
        ProcessMatches(count); // 0x004ccf42
        if (count > 2) found = 1;

        // ===== Direction 3: anti-diagonal "/" =====
        for (n = 0; n < 22; n++) { Matches[n].Cell = 0; Matches[n].Col = 0; Matches[n].Row = 0; }
        Matches[0].Cell = center;
        count = 1;
        Matches[0].Col = col;
        Matches[0].Row = row;
        c = col + 1; r = row - 1;
        while (r >= 0) {
            if (Board[r * 10 + c].Type != type) break;
            Matches[count].Cell = &Board[r * 10 + c];
            Matches[count].Col = c;
            Matches[count].Row = r;
            count++;
            c++;
            if (c >= 10) break;
            r--;
        }
        c = col - 1; r = row + 1;
        while (r < 12) {
            if (Board[r * 10 + c].Type != type) break;
            Matches[count].Cell = &Board[r * 10 + c];
            Matches[count].Col = c;
            Matches[count].Row = r;
            count++;
            c--;
            if (c < 0) break;
            r++;
        }
        ProcessMatches(count); // 0x004ccf42
        if (count > 2) found = 1;

        // ===== Direction 4: main diagonal "\" =====
        for (n = 0; n < 22; n++) { Matches[n].Cell = 0; Matches[n].Col = 0; Matches[n].Row = 0; }
        Matches[0].Cell = center;
        count = 1;
        Matches[0].Col = col;
        Matches[0].Row = row;
        c = col - 1; r = row - 1;
        while (r >= 0) {
            if (Board[r * 10 + c].Type != type) break;
            Matches[count].Cell = &Board[r * 10 + c];
            Matches[count].Col = c;
            Matches[count].Row = r;
            count++;
            c--;
            if (c < 0) break;
            r--;
        }
        c = col + 1; r = row + 1;
        while (r < 12) {
            if (Board[r * 10 + c].Type != type) break;
            Matches[count].Cell = &Board[r * 10 + c];
            Matches[count].Col = c;
            Matches[count].Row = r;
            count++;
            c++;
            if (c >= 10) break;
            r++;
        }
        ProcessMatches(count); // 0x004ccf42
        if (count > 2) found = 1;

        if (found) ResetColumnCell(center);
    }
}
