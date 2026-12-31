// 0x005a6d00 CSliderWnd::UpdateThumb (MMOBUGS EQClasses.h:4086, eqgame.h:440 0x5A6D00): the thumb's offset in the middle range for the value:
// Range * value / (NumTicks - 1)
#include "CSliderWnd.h"
void CSliderWnd::UpdateThumb()   // 0x005a6d00
{
    ThumbPos = (Range * current_val) / (NumTicks - 1);
}
