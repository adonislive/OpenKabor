#include "CCharacterSelect.h"
// 0x0040f1f1 CCharacterSelect_EnableButtons
// MMOBUGS's list's name only (EQClasses.h:1108, void EnableButtons(bool)); ours: SetButtonsEnabledState. It sets
// IsEnabled on the 8 character buttons and the Explore, Enter World and Delete buttons. Callers: OnProcessFrame
// 0x0040f23b (1) and WndNotification 0x0040f278 (0, after it opens the delete confirmation).

void CCharacterSelect::EnableButtons(bool state)   // 0x0040f1f1 (bool: MMOBUGS's list; ours was char)
{
    for (int i = 0; i < 8; i++) {
        if (CharButton[i])
            CharButton[i]->IsEnabled = state;
    }
    if (ExploreButton)
        ExploreButton->IsEnabled = state;
    if (EnterWorldButton)
        EnterWorldButton->IsEnabled = state;
    if (DeleteButton)
        DeleteButton->IsEnabled = state;
}
