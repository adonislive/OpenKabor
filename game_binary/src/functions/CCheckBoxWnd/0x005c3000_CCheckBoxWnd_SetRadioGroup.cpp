#include "CCheckBoxWnd.h"
// 0x005c3000 CCheckBoxWnd::SetRadioGroup (Mac, MMOBUGS EQClasses.h:1195): stores the radio group, then takes the radio look
// (SetRadioLook 0x005c3230)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
void CCheckBoxWnd::SetRadioGroup(CRadioGroup* group)   // 0x005c3000
{
    RadioGroup = group;
    SetRadioLook();   // 0x005c3230
}
