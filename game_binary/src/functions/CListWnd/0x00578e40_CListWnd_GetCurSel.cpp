// 0x00578e40 CListWnd::GetCurSel (MMOBUGS, Mac GetCurSel() const): CurSel, or -1 past the last line

#include "CListWnd.h"
#pragma optimize("t", on)


int CListWnd::GetCurSel() const {   // 0x00578e40
    int sel = CurSel;
    if (sel >= Lines.count) sel = -1;
    return sel;
}

#pragma optimize("", on)
