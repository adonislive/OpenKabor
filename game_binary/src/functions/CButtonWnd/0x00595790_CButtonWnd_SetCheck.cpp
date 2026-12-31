#include "CButtonWnd.h"
// 0x00595790 CButtonWnd::SetCheck (Zeal ui_hotbutton.cpp:88, MMOBUGS eqgame.h:589): stores Checked
#pragma optimize("t", on)
void CButtonWnd::SetCheck(bool isChecked)   // 0x00595790
{
    if (Checked != isChecked) {
        Checked = isChecked;
    }
}
#pragma optimize("", on)
// was here: a copy of CTabWnd::IndexInBounds (0x00593e90, its own file CTabWnd/0x00593e90_...) as CButtonWnd_ivti::g_0x00593e90;
// it spelled ?g_0x00593740@CButtonWnd_ivti@@QAEHXZ, which no file defines, and its own name had no referencer (not-in-audit unit).
