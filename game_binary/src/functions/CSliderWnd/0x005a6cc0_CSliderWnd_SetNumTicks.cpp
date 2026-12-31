
// 0x005a6cc0 CSliderWnd::SetNumTicks (Mac, MMOBUGS EQClasses.h:4066): sets the tick count (at least 2), lays the middle range out again
// (UpdateMiddleRange 0x005a6d20) and sets the value again so it fits (SetValue 0x005a6c70 of GetValue 0x005a6d80)
#pragma optimize("t", on)

#include "CSliderWnd.h"
void CSliderWnd::SetNumTicks(int n)   // 0x005a6cc0
{
    if (n < 2)
        n = 2;
    NumTicks = n;
    UpdateMiddleRange(); // 0x005a6d20
    SetValue(GetValue()); // 0x005a6c70 ; 0x005a6d80
}
