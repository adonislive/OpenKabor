// 0x00579af0 CListWnd::SetCurSel (MMOBUGS, Mac SetCurSel(int)): CurSel = sel, or -1 out of range

#include "CListWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
void CListWnd::SetCurSel(int sel) {
    if (sel < 0 || sel >= Lines.count) sel = -1;
    CurSel = sel;
}
