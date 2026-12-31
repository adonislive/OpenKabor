#include "EQ_Columns.h"
// 0x004cc731 EQ_Columns_ProcessButton
// EQ_Columns handler -- member fn, ECX=this, RET 8, frameless (FPO)
// args: short buttonGroup, short button ; reads f10/f84/f9f0 ; vcall vtbl[2]; Restart 0x004cba14; SetPause 0x004cbd33



void EQ_Columns::ProcessButton(short buttonGroup, short button)   // 0x004cc731
{
    if (Active == 0) return;
    if (buttonGroup != 0) return;
    switch (button) {
    case 0:
        {
            int st = GameState;
            if (st == 1 || st == 3) {
                SetPause(1 - Paused); // 0x004cbd33
            }
        }
        break;
    case 1:
        Deactivate();
        break;
    case 2:
        Restart();
        break;
    }
}
