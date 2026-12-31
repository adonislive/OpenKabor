// 0x005a6bc0 CSliderWnd::HandleLButtonUpAfterHeld (Mac, MMOBUGS EQClasses.h:4074 HandleLButtonUpAfterHeld(CXPoint, unsigned int)): the release after a
// hold is a plain release (HandleLButtonUp 0x005a7310)

#pragma optimize("t", on)


#include "CSliderWnd.h"
int CSliderWnd::HandleLButtonUpAfterHeld(int a, int b, unsigned int c)   // 0x005a6bc0
{
    return HandleLButtonUp(a, b, (int)c);
}
#pragma optimize("", on)
