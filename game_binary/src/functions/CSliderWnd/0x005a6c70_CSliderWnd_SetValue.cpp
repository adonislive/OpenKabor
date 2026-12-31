#include "CXWnd.h"



#pragma optimize("t", on)
#include "CSliderWnd.h"
// 0x005a6c70 CSliderWnd::SetValue (Mac, MMOBUGS EQClasses.h:4067, eqgame.h:439 0x5A6C70): keeps the value in 0..NumTicks-1; when it changes, moves
// the thumb (UpdateThumb 0x005a6d00) and notifies the parent (WndNotification 0x00575470, message 0xD, the value)
void CSliderWnd::SetValue(int value)   // 0x005a6c70
{
    if (value < 0)
        value = 0;
    else if (value >= NumTicks)
        value = NumTicks - 1;
    if (current_val != value) {
        current_val = value;
        UpdateThumb(); // 0x005a6d00
        if (ParentWnd) {
            ParentWnd->WndNotification(this, 0xd, (void*)current_val);
        }
    }
}
