#include "CSliderWnd.h"
// 0x005a6fb0 CSliderWnd::SetThumbToOffset (MMOBUGS EQClasses.h:4084 void SetThumbToOffset(int); our earlier name: SetScaledSliderValue): the value for
// an offset into the middle range: SetValue 0x005a6c70 of NumTicks * offset / Range
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
void CSliderWnd::SetThumbToOffset(int offset)   // 0x005a6fb0
{
    SetValue((NumTicks * offset) / Range); // 0x005a6c70
}
