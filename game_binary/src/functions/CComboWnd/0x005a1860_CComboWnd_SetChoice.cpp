#include "CListWnd.h"


// 0x005a1860 CComboWnd::SetChoice (Mac, MMOBUGS; Zeal): selects that line of its list (CListWnd::SetCurSel 0x00579af0), the last one when past the end
#pragma optimize("t", on)
#include "CComboWnd.h"
void CComboWnd::SetChoice(int choice)   // 0x005a1860
{
    CListWnd* lw = ListWnd;
    if (choice < lw->Lines.count) {
        lw->SetCurSel(choice); // 0x00579af0
    } else {
        lw->SetCurSel(lw->Lines.count - 1); // 0x00579af0
    }
}
#pragma optimize("", on)
