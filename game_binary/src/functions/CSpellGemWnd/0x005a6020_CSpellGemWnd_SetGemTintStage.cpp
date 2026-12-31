#include "CSpellGemWnd.h"

// 0x005a6020 CSpellGemWnd::SetGemTintStage (Mac, MMOBUGS; our earlier name: setGaugeState): sets spellstate; a change to 2 restarts the tint at stage 10
#pragma optimize("t", on)
void CSpellGemWnd::SetGemTintStage(int newState)   // 0x005a6020
{
    if (newState != spellstate) {
        if (newState == 2) gemTintStage = 10;
        spellstate = newState;
    }
}
#pragma optimize("", on)
