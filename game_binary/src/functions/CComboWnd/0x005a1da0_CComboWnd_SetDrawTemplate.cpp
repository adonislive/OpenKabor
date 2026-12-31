#include "CListWnd.h"
#include "CComboWnd.h"
// 0x005a1da0 CComboWnd::SetDrawTemplate (Mac, MMOBUGS): sets its own draw template and its list's (slot 58)

#pragma optimize("t", on)



void CComboWnd::SetDrawTemplate(CXWndDrawTemplate* arg)   // 0x005a1da0
{
    DrawTemplate = arg;
    if (ListWnd) {
        ListWnd->SetDrawTemplate(arg);
    }
}
#pragma optimize("", on)
