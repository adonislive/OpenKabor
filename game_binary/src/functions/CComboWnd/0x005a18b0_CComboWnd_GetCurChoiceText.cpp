// 0x005a18b0 CComboWnd::GetCurChoiceText (Mac, MMOBUGS; our earlier name: GetSelectedItemText): the text of its list's current line
#include "CListWnd.h"


#pragma optimize("t", on)
#include "CComboWnd.h"
CXStr CComboWnd::GetCurChoiceText() const   // 0x005a18b0
{
    return ListWnd->GetItemText(GetCurChoice(), 0); // 0x005a18a0
}
#pragma optimize("", on)
