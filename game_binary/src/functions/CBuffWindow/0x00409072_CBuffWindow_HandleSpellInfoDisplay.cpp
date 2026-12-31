#include "CBuffWindow.h"
#include "CItemDisplayWnd.h"
#include "EQ_PC.h"
// 0x00409072 CBuffWindow_HandleSpellInfoDisplay

#include "EQ_Character.h"



void CBuffWindow::HandleSpellInfoDisplay(volatile int controlId)
{
    int i;
    for (i = 0; i < 15; ++i) {
        if (controlId == (int)Buff[i]) goto found;
    }
    return;
found:
    if (!g_pCharInfo->IsValidAffect(i)) return;

    if (g_pItemDisplayWnd->IsActivated != 0) {
        g_pItemDisplayWnd->Deactivate();
        return;
    }

    g_pItemDisplayWnd->SetSpell(
        g_pCharInfo->GetBuff((short)i)->SpellId,   // 0x004c465a
        0, -1);
    g_pItemDisplayWnd->Activate();
}
