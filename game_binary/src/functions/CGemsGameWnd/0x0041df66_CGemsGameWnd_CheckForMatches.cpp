#include "CGemsGameWnd.h"
// 0x0041df66 CGemsGameWnd_CheckForMatches  __thiscall RET 8
// match-3 gem scanner: 4 directions x (clear buf, seed center, 2 scans, ProcessMatches 0x0041dee4)
// buffer entry = MatchSlot{cell,col,row}; clear loop anchors int* at .col (this+0x46c), -4/0/+4.



#include "EQ_Columns.h"
void CGemsGameWnd::CheckForMatches(int col, int row)   // 0x0041df66
{
    int found = 0;
    GemCell* center = &Cells[row * 10 + col];

    if (center->BlockType >= 1) {
        int type;
        int count;
        int r, c;
        int m;
        int n;

        // ===== Direction 1: vertical (col fixed, row varies) =====
        m = 0; n = 22;
        do { Matches[m].cell = 0; Matches[m].col = 0; Matches[m].row = 0; m++; } while (--n);
        type = center->BlockType;
        Matches[0].cell = center;
        count = 1;
        Matches[0].col = col;
        Matches[0].row = row;
        for (r = row + 1; r < 12; r++) {
            if (Cells[r * 10 + col].BlockType != type) break;
            Matches[count].cell = &Cells[r * 10 + col];
            Matches[count].col = col;
            Matches[count].row = r;
            count++;
        }
        for (r = row - 1; r >= 0; r--) {
            if (Cells[r * 10 + col].BlockType != type) break;
            Matches[count].cell = &Cells[r * 10 + col];
            Matches[count].col = col;
            Matches[count].row = r;
            count++;
        }
        ProcessMatches(count); // 0x0041dee4
        if (count > 2) found = 1;

        // ===== Direction 2: horizontal (row fixed, col varies) =====
        m = 0; n = 22;
        do { Matches[m].cell = 0; Matches[m].col = 0; Matches[m].row = 0; m++; } while (--n);
        Matches[0].cell = center;
        count = 1;
        Matches[0].col = col;
        Matches[0].row = row;
        for (c = col + 1; c < 10; c++) {
            if (Cells[row * 10 + c].BlockType != type) break;
            Matches[count].cell = &Cells[row * 10 + c];
            Matches[count].col = c;
            Matches[count].row = row;
            count++;
        }
        for (c = col - 1; c >= 0; c--) {
            if (Cells[row * 10 + c].BlockType != type) break;
            Matches[count].cell = &Cells[row * 10 + c];
            Matches[count].col = c;
            Matches[count].row = row;
            count++;
        }
        ProcessMatches(count); // 0x0041dee4
        if (count > 2) found = 1;

        // ===== Direction 3: anti-diagonal "/" =====
        m = 0; n = 22;
        do { Matches[m].cell = 0; Matches[m].col = 0; Matches[m].row = 0; m++; } while (--n);
        Matches[0].cell = center;
        count = 1;
        Matches[0].col = col;
        Matches[0].row = row;
        c = col + 1; r = row - 1;
        while (r >= 0) {
            if (Cells[r * 10 + c].BlockType != type) break;
            Matches[count].cell = &Cells[r * 10 + c];
            Matches[count].col = c;
            Matches[count].row = r;
            count++;
            c++;
            if (c >= 10) break;
            r--;
        }
        c = col - 1; r = row + 1;
        while (r < 12) {
            if (Cells[r * 10 + c].BlockType != type) break;
            Matches[count].cell = &Cells[r * 10 + c];
            Matches[count].col = c;
            Matches[count].row = r;
            count++;
            c--;
            if (c < 0) break;
            r++;
        }
        ProcessMatches(count); // 0x0041dee4
        if (count > 2) found = 1;

        // ===== Direction 4: main diagonal "\" =====
        m = 0; n = 22;
        do { Matches[m].cell = 0; Matches[m].col = 0; Matches[m].row = 0; m++; } while (--n);
        Matches[0].cell = center;
        count = 1;
        Matches[0].col = col;
        Matches[0].row = row;
        c = col - 1; r = row - 1;
        while (r >= 0) {
            if (Cells[r * 10 + c].BlockType != type) break;
            Matches[count].cell = &Cells[r * 10 + c];
            Matches[count].col = c;
            Matches[count].row = r;
            count++;
            c--;
            if (c < 0) break;
            r--;
        }
        c = col + 1; r = row + 1;
        while (r < 12) {
            if (Cells[r * 10 + c].BlockType != type) break;
            Matches[count].cell = &Cells[r * 10 + c];
            Matches[count].col = c;
            Matches[count].row = r;
            count++;
            c++;
            if (c >= 10) break;
            r++;
        }
        ProcessMatches(count); // 0x0041dee4
        if (count > 2) found = 1;

        if (found) ((EQ_Columns*)this)->ResetColumnCell((EQ_Cell*)(center));   // 0x004ccf2d: the original calls EQ_Columns' body here
    }
}
