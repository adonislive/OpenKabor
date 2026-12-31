#include "CSliderWnd.h"

// 0x005a6d80 CSliderWnd::GetValue (Mac, MMOBUGS EQClasses.h:4065 int GetValue() const, eqgame.h:438 0x5A6D80; our earlier name: GetValue2): the value
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CSliderWnd::GetValue() const   // 0x005a6d80
{ return current_val; }
