#include "CListWnd.h"


// 0x005a1720 CComboWnd::SetColors (Mac, MMOBUGS): its list's three colours (CListWnd::SetColors 0x0057c7b0)
#pragma optimize("t", on)
#include "CComboWnd.h"
void CComboWnd::SetColors(unsigned long c1, unsigned long c2, unsigned long c3)   // 0x005a1720
{
    ListWnd->SetColors(c1, c2, c3); // 0x0057c7b0
    TextColor = c1;
}
#pragma optimize("", on)
