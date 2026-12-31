#include "CCharacterSelect.h"

// 0x0040f3e0 CCharacterSelect_Quit
// Mac's, PPC's and MMOBUGS's list's name (__ZN16CCharacterSelect4QuitEv, Quit__16CCharacterSelectFv, EQClasses.h:1093);
// ours: ActivateBackButton. It sets BackButtonActive and deactivates the screen.
// Callers: WndNotification 0x0040f278 (the Quit button), 0x00525a91 (ProcessNewUICharacterSelectKeys) and
// 0x0052593a (ProcessCharacterSelectKeys).
// removed (eqgame /O1): #pragma optimize("t", on)
void CCharacterSelect::Quit()   // 0x0040f3e0
{
    BackButtonActive = 1;
    Deactivate();
}
#pragma optimize("s", on)
