#include "CCheckBoxWnd.h"
#include "CButtonWnd.h"

// 0x005c32b0 CCheckBoxWnd::HandleMouseMove (Mac, MMOBUGS EQClasses.h:1192): while a button is held, the box shows the other state from
// before the press when the mouse is over it (CXWnd::GetScreenRect 0x005751c0) and that state when it is outside
// (CButtonWnd::SetCheck 0x00595790); returns 0

#include "CXWnd.h"

#pragma optimize("t", on)
int CCheckBoxWnd::HandleMouseMove(int p0, int p1, unsigned int p2)   // 0x005c32b0
{
    if (MouseButtonState & 3) {
        CXRect r = GetScreenRect(); // 0x005751c0
        if (p0 >= r.left && p0 < r.right && p1 >= r.top && p1 < r.bottom) {
            SetCheck(*(bool*)&PrevChecked == 0);   // PrevChecked read as the bool SetCheck takes (no normalising compare) // 0x00595790
        } else {
            SetCheck(*(bool*)&PrevChecked);   // PrevChecked read as the bool SetCheck takes, as above (measured: SetCheck(PrevChecked) normalises it and changes the code) // 0x00595790
        }
    }
    return 0;
}
#pragma optimize("", on)
