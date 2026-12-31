// 0x005a18a0 CComboWnd::GetCurChoice (Mac, MMOBUGS): its list's current line (CListWnd::GetCurSel 0x00578e40)
#include "CComboWnd.h"
#include "CListWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CComboWnd::GetCurChoice() const   // 0x005a18a0
{
    return ListWnd->GetCurSel(); // 0x00578e40
}
