// 0x00594900 CButtonWnd::SetRadioGroup (Mac, MMOBUGS SetRadioGroup(CRadioGroup*)): RadioGroup = the group;
// CSidlScreenWnd::AddButtonToRadioGroup 0x0056f150 calls it
#include "CButtonWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
void CButtonWnd::SetRadioGroup(CRadioGroup* group)   // 0x00594900
{
    RadioGroup = group;
}
