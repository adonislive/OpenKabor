// COMPILE_FLAGS: /O2
#pragma optimize("s", on)   // CXStr's inline members defined /Os: its out-of-line ~CXStr / copy ctor are the binary's (CXStr checklist item 15)
#include "CXStr.h"
#pragma optimize("", on)     // back to this file's /O2
// 0x0057a210 CListWnd::SetColumnLabel (MMOBUGS SetColumnLabel(int, CXStr); was ours, SetComboBoxText): a column in range takes the text as its label; column 0 sets the window text too
// Source shape: the range test wraps the assignment, so operator[]'s own length check stays, and /O2 keeps the two destructor paths apart,
// as eqgame has them
#include "CListWnd.h"
#include "SListWndColumn.h"   // the column
#include "Interlocked.h"





void CListWnd::SetColumnLabel(int col, CXStr label) {   // 0x0057a210
    if (col == 0) {
        SetWindowTextA(label);   // slot 59 (CXWnd's 0x00402377)
    } else if (col < 0) {
        goto done;
    }
    if (col < Columns.count) {
        Columns[col].Text = label;
        return;
    }
done:
    ;
}
