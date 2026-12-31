// 0x005a4560 CEditWnd::SetEditable (Mac, MMOBUGS): sets Editable; a window made read-only gives up the focus (ClrFocus 0x005722c0)
#include "CEditWnd.h"


#pragma optimize("t", on)
void CEditWnd::SetEditable(bool editable)   // 0x005a4560
{
    Editable = editable;
    if (!editable) {
        if (HasFocus()) // 0x005722f0
            ClrFocus(); // 0x005722c0
    }
}
