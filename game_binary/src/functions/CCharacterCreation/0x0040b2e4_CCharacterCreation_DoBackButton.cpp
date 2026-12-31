#include "CCharacterCreation.h"

// 0x0040b2e4 CCharacterCreation_DoBackButton
// thiscall, 0 stack params

void CCharacterCreation::DoBackButton()   // 0x0040b2e4
{
    if (WaitingForNameApproval) return;
    int screen = CurrentScreen;
    if (screen <= 0) {
        ReturnToCharSelect = 1;
    } else {
        ActivateScreen(screen - 1); // 0x0040b6ae
    }
}
